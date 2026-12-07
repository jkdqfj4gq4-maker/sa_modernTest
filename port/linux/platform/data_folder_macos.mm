// macOS: the data folder chosen at first start (#4673, docs/macos-port.md#folders). A .app started from the Finder (or
// `open`) starts in / with no arguments, so when neither the remembered folder nor the .app's own folder is the game's,
// paths.cpp asks here: a folder chooser (NSOpenPanel) until the player picks a folder with models/gta3.img and
// data/gta.dat, or cancels. Before SDL starts, so this makes the application's NSApp itself.
//
// Tests: $GTASA_PORT_DATA_CHOOSE stands for the player's pick (no panel), and $GTASA_PORT_NO_MESSAGE_BOX shows none
// (CI: the data-folder message and exit 1, as before).
#include <TargetConditionals.h>
#if TARGET_OS_IPHONE
#import <Foundation/Foundation.h>
#else
#import <AppKit/AppKit.h>
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <string>

namespace {

bool HasGame(const std::string &folder)
{
    return access((folder + "/models/gta3.img").c_str(), R_OK) == 0 &&
           access((folder + "/data/gta.dat").c_str(), R_OK) == 0;
}

}  // namespace

#if TARGET_OS_IPHONE
// iOS (the sideloaded app): the game's folder is the app's Documents folder, which the Files app shows (Info.plist's
// UIFileSharingEnabled), or one folder inside it. Before main: stderr goes to Documents/gtasa-log.txt, GTASA_PORT_TRACE
// is on, and the user folder (saves, settings) is Documents/u: short enough for the game's 100-byte save-name buffer.
namespace {

std::string DocumentsFolder()
{
    NSArray *dirs = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES);
    return dirs.count ? std::string([(NSString *)dirs[0] fileSystemRepresentation]) : std::string();
}

std::string FindGameIn(const std::string &folder)
{
    if (HasGame(folder))
        return folder;
    NSArray *items = [[NSFileManager defaultManager]
        contentsOfDirectoryAtPath:[NSString stringWithUTF8String:folder.c_str()] error:nil];
    for (NSString *name in items)
    {
        std::string inside = folder + "/" + [name fileSystemRepresentation];
        if (HasGame(inside))
            return inside;
    }
    return std::string();
}

__attribute__((constructor)) void IOSSetup()
{
    @autoreleasepool
    {
        std::string docs = DocumentsFolder();
        if (docs.empty())
            return;
        setenv("GTASA_PORT_TRACE", "1", 0);
        if (!getenv("GTASA_USER_DIR"))
            setenv("GTASA_USER_DIR", (docs + "/u").c_str(), 1);
        freopen((docs + "/gtasa-log.txt").c_str(), "w", stderr);
        setvbuf(stderr, NULL, _IOLBF, 0);
    }
}

}  // namespace
#endif

// The folder the player chose, or "" if they cancelled (or no panel can be shown)
std::string PortChooseDataFolder()
{
    if (const char *test = getenv("GTASA_PORT_DATA_CHOOSE"))
        return test;
    if (getenv("GTASA_PORT_NO_MESSAGE_BOX"))
        return std::string();
#if TARGET_OS_IPHONE
    std::string chosen;
    @autoreleasepool
    {
        std::string docs = DocumentsFolder();
        chosen = docs.empty() ? std::string() : FindGameIn(docs);
        if (chosen.empty() && !docs.empty())
        {
            NSString *note = @"Copy your PC GTA San Andreas folder (the one with the models and data folders) into this "
                             @"Documents folder, then start the game again.\n";
            [note writeToFile:[NSString stringWithUTF8String:(docs + "/PUT-GAME-HERE.txt").c_str()]
                   atomically:YES
                     encoding:NSUTF8StringEncoding
                        error:nil];
        }
    }
    fprintf(stderr, "gta_sa: iOS data folder: %s\n", chosen.empty() ? "not found in Documents" : chosen.c_str());
    return chosen;
#else
    std::string chosen;
    @autoreleasepool
    {
        [NSApplication sharedApplication];
        [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular];
        [NSApp activateIgnoringOtherApps:YES];
        NSString *message = @"Choose the folder of your copy of GTA: San Andreas for PC (the one with the models and "
                            @"data folders).";
        while (true)
        {
            NSOpenPanel *panel = [NSOpenPanel openPanel];
            panel.canChooseDirectories = YES;
            panel.canChooseFiles = NO;
            panel.allowsMultipleSelection = NO;
            panel.canCreateDirectories = NO;
            panel.title = @"GTA: San Andreas";
            panel.message = message;
            panel.prompt = @"Choose";
            if ([panel runModal] != NSModalResponseOK || panel.URLs.count == 0)
                break;
            const char *path = panel.URLs[0].fileSystemRepresentation;
            if (path && HasGame(path))
            {
                chosen = path;
                break;
            }
            message = [NSString stringWithFormat:@"%s isn't the game's folder: it has no models/gta3.img or "
                                                 @"data/gta.dat. Choose the folder of your copy of GTA: San Andreas "
                                                 @"for PC.",
                                                 path ? path : "That"];
        }
    }
    fprintf(stderr, "gta_sa: data folder chooser: %s\n", chosen.empty() ? "cancelled" : chosen.c_str());
    return chosen;
#endif
}
