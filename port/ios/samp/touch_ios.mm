// iOS touch controls: a virtual game controller drawn over the game's window
#import <UIKit/UIKit.h>
#include <SDL.h>
#include <SDL_syswm.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#import <CoreText/CoreText.h>

namespace {

extern "C" void samp_ios_weapon_cycle(int dir);
extern "C" int samp_ios_td_select(void);
extern "C" void samp_ios_td_tap(float x, float y, float w, float h);
SDL_Joystick *vpad;
enum { KIND_STICK, KIND_BUTTON, KIND_TRIGGER };
struct Ctl
{
    int kind, id;
    float x, y, r;
    const char *label;
};
const int MAX_CTL = 20;
int gEmptyLook = 0, gWeaponButtons = 1;
// Documents/samp.ini: reads touch_empty and weapon_buttons, and adds whichever of them (or the whole file) is missing, at every launch.
// touch_empty = mouse (empty screen passes the touch to the game as a mouse: cursor, left click = punch/fire)
// touch_empty = look  (dragging empty screen turns the camera)
void IOSTouchCfg()
{
    const char *home = getenv("HOME");
    char path[512];
    snprintf(path, sizeof(path), "%s/Documents/samp.ini", home ? home : ".");
    bool hasEmpty = false, hasWeap = false, hasFile = false;
    FILE *f = fopen(path, "r");
    if (f)
    {
        hasFile = true;
        char line[256];
        while (fgets(line, sizeof(line), f))
        {
            char *e = strchr(line, '=');
            if (!e || line[0] == ';') continue;
            *e++ = 0;
            char *k = line;
            while (*k == ' ') k++;
            char *v = e;
            while (*v == ' ') v++;
            v[strcspn(v, "\r\n")] = 0;
            if (!strncmp(k, "touch_empty", 11)) { hasEmpty = true; gEmptyLook = !strncmp(v, "look", 4); }
            else if (!strncmp(k, "weapon_buttons", 14)) { hasWeap = true; gWeaponButtons = atoi(v) != 0; }
        }
        fclose(f);
    }
    if (hasEmpty && hasWeap) return;
    f = fopen(path, hasFile ? "a" : "w");
    if (!f) return;
    if (hasFile) fputs("\n", f);
    else fputs("host=94.23.145.137\nport=7776\nnick=IosPlayer\n", f);
    if (!hasEmpty) fputs("; touch_empty: mouse = empty screen is a mouse (cursor, tap punches/fires), look = drag empty screen to turn the camera\ntouch_empty=mouse\n", f);
    if (!hasWeap) fputs("; weapon_buttons: 1 = show the W- and W+ weapon switch buttons, 0 = hide them\nweapon_buttons=1\n", f);
    fclose(f);
}

void Add(Ctl *c, int &n, int kind, int id, float x, float y, float r, const char *label)
{
    Ctl &t = c[n++];
    t.kind = kind; t.id = id; t.x = x; t.y = y; t.r = r; t.label = label;
}

int Layout(CGSize s, Ctl *c)
{
    float w = s.width, h = s.height, r = h * 0.095f, d = h * 0.17f;
    int n = 0;
    Add(c, n, KIND_STICK, 0, w * 0.14f, h * 0.70f, h * 0.20f, "");
    float fx = w * 0.86f, fy = h * 0.68f;
    Add(c, n, KIND_BUTTON, SDL_CONTROLLER_BUTTON_Y, fx, fy - d, r, "\xE2\x96\xB3");
    Add(c, n, KIND_BUTTON, SDL_CONTROLLER_BUTTON_A, fx, fy + d, r, "\xE2\x9C\x95");
    Add(c, n, KIND_BUTTON, SDL_CONTROLLER_BUTTON_X, fx - d, fy, r, "\xE2\x96\xA1");
    Add(c, n, KIND_BUTTON, SDL_CONTROLLER_BUTTON_B, fx + d, fy, r, "\xE2\x97\x8B");
    Add(c, n, KIND_TRIGGER, SDL_CONTROLLER_AXIS_TRIGGERLEFT, w * 0.07f, h * 0.20f, h * 0.07f, "L2");
    Add(c, n, KIND_BUTTON, SDL_CONTROLLER_BUTTON_LEFTSHOULDER, w * 0.07f, h * 0.38f, h * 0.07f, "L1");
    Add(c, n, KIND_TRIGGER, SDL_CONTROLLER_AXIS_TRIGGERRIGHT, w * 0.93f, h * 0.28f, h * 0.07f, "R2");
    Add(c, n, KIND_BUTTON, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, w * 0.93f, h * 0.44f, h * 0.07f, "R1");
    Add(c, n, KIND_BUTTON, SDL_CONTROLLER_BUTTON_LEFTSTICK, w * 0.31f, h * 0.84f, h * 0.055f, "L3");
    Add(c, n, KIND_BUTTON, SDL_CONTROLLER_BUTTON_RIGHTSTICK, w * 0.69f, h * 0.88f, h * 0.055f, "R3");
    Add(c, n, KIND_BUTTON, SDL_CONTROLLER_BUTTON_START, w * 0.50f, h * 0.07f, h * 0.05f, "II");
    Add(c, n, KIND_BUTTON, SDL_CONTROLLER_BUTTON_BACK, w * 0.58f, h * 0.07f, h * 0.05f, "SEL");
    if (gWeaponButtons)
    {
        Add(c, n, KIND_BUTTON, 1000, w * 0.74f, h * 0.07f, h * 0.05f, "W-");
        Add(c, n, KIND_BUTTON, 1001, w * 0.84f, h * 0.07f, h * 0.05f, "W+");
    }
    return n;
}

__attribute__((constructor)) void TouchHints()
{
    setenv("SDL_ACCELEROMETER_AS_JOYSTICK", "0", 1);
    setenv("GTASA_PORT_PLAY", "1", 1); // STEP1BOOT
    setenv("SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS", "1", 1);
}

}  // namespace

@interface TouchView : UIView
@end

@implementation TouchView {
    NSMutableDictionary *assigned;
    NSMutableDictionary *where;
    Ctl ctl[MAX_CTL];
    int nctl;
    float stickX, stickY;
    bool down[MAX_CTL];
    id lookKey; // TOUCHLOOK: the finger that is turning the camera
    CGPoint lookStart;
}

- (instancetype)initWithFrame:(CGRect)frame
{
    self = [super initWithFrame:frame];
    if (self)
    {
        self.multipleTouchEnabled = YES;
        self.opaque = NO;
        self.backgroundColor = [UIColor clearColor];
        self.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
        assigned = [NSMutableDictionary dictionary];
        where = [NSMutableDictionary dictionary];
        nctl = Layout(frame.size, ctl);
    }
    return self;
}

- (int)controlAt:(CGPoint)p
{
    nctl = Layout(self.bounds.size, ctl);
    for (int i = 0; i < nctl; i++)
    {
        float rad = ctl[i].kind == KIND_STICK ? ctl[i].r * 1.4f : ctl[i].r * 1.25f;
        if (hypotf(p.x - ctl[i].x, p.y - ctl[i].y) <= rad)
            return i;
    }
    return -1;
}

- (BOOL)hasDialog:(UIView *)v
{
    if ([v isKindOfClass:NSClassFromString(@"DlgCard")])
        return YES;
    for (UIView *s in v.subviews)
        if ([self hasDialog:s])
            return YES;
    return NO;
}

- (UIView *)hitTest:(CGPoint)point withEvent:(UIEvent *)event
{
    if ([self controlAt:point] >= 0)
        return self;
    // leave every touch alone while a server dialog is on screen
    if ([self hasDialog:self.window]) return nil;
    // touch_empty=mouse: empty screen is not ours, so SDL turns the touch into the mouse; touch_empty=look: we turn the camera
    // while the server's SelectTextDraw is on, a tap on empty screen is ours: it is the click on a textdraw
    if (samp_ios_td_select()) return self;
    return gEmptyLook ? self : nil;
}

- (void)update
{
    nctl = Layout(self.bounds.size, ctl);
    memset(down, 0, sizeof(down));
    stickX = stickY = 0;
    for (id key in assigned)
    {
        int i = [assigned[key] intValue];
        CGPoint p = [where[key] CGPointValue];
        if (i >= nctl)
            continue;
        if (ctl[i].kind == KIND_STICK)
        {
            float vx = (p.x - ctl[i].x) / ctl[i].r, vy = (p.y - ctl[i].y) / ctl[i].r;
            float len = hypotf(vx, vy);
            if (len > 1.0f) { vx /= len; vy /= len; }
            stickX = vx; stickY = vy;
        }
        else
            down[i] = true;
    }
    if (vpad)
    {
        SDL_JoystickSetVirtualAxis(vpad, SDL_CONTROLLER_AXIS_LEFTX, (Sint16)(stickX * 32767));
        SDL_JoystickSetVirtualAxis(vpad, SDL_CONTROLLER_AXIS_LEFTY, (Sint16)(stickY * 32767));
        float lookX = 0, lookY = 0;
        if (lookKey && where[lookKey])
        {
            CGPoint lp = [where[lookKey] CGPointValue];
            float reach = self.bounds.size.height * 0.15f;
            lookX = fmaxf(-1.0f, fminf(1.0f, (lp.x - lookStart.x) / reach));
            lookY = fmaxf(-1.0f, fminf(1.0f, (lp.y - lookStart.y) / reach));
        }
        SDL_JoystickSetVirtualAxis(vpad, SDL_CONTROLLER_AXIS_RIGHTX, (Sint16)(lookX * 32767));
        SDL_JoystickSetVirtualAxis(vpad, SDL_CONTROLLER_AXIS_RIGHTY, (Sint16)(lookY * 32767));
        for (int i = 0; i < nctl; i++)
        {
            if (ctl[i].kind == KIND_BUTTON && ctl[i].id >= 1000)
            {
                static bool prevW[MAX_CTL];
                if (down[i] && !prevW[i]) samp_ios_weapon_cycle(ctl[i].id == 1000 ? -1 : 1);
                prevW[i] = down[i];
            }
            else if (ctl[i].kind == KIND_BUTTON)
                SDL_JoystickSetVirtualButton(vpad, ctl[i].id, down[i] ? 1 : 0);
            else if (ctl[i].kind == KIND_TRIGGER)
                SDL_JoystickSetVirtualAxis(vpad, ctl[i].id, down[i] ? 32767 : -32768);
        }
    }
    [self setNeedsDisplay];
}

- (void)touchesBegan:(NSSet *)touches withEvent:(UIEvent *)event
{
    for (UITouch *t in touches)
    {
        CGPoint p = [t locationInView:self];
        id key = [NSValue valueWithNonretainedObject:t];
        int i = [self controlAt:p];
        if (i >= 0)
            assigned[key] = [NSNumber numberWithInt:i];
            else if (!lookKey && gEmptyLook)
            {
                lookKey = key;
                lookStart = p;
            }
        where[key] = [NSValue valueWithCGPoint:p];
    }
    [self update];
}

- (void)touchesMoved:(NSSet *)touches withEvent:(UIEvent *)event
{
    for (UITouch *t in touches)
        where[[NSValue valueWithNonretainedObject:t]] = [NSValue valueWithCGPoint:[t locationInView:self]];
    [self update];
}

- (void)touchesEnded:(NSSet *)touches withEvent:(UIEvent *)event
{
    for (UITouch *t in touches)
    {
        id key = [NSValue valueWithNonretainedObject:t];
        if (!assigned[key] && samp_ios_td_select())
        {
            CGPoint tp = [t locationInView:self];
            samp_ios_td_tap(tp.x, tp.y, self.bounds.size.width, self.bounds.size.height);
        }
        [assigned removeObjectForKey:key];
        if ([key isEqual:lookKey])
            lookKey = nil;
        [where removeObjectForKey:key];
    }
    [self update];
}

- (void)touchesCancelled:(NSSet *)touches withEvent:(UIEvent *)event
{
    [self touchesEnded:touches withEvent:event];
}

- (void)drawRect:(CGRect)rect
{
    nctl = Layout(self.bounds.size, ctl);
    for (int i = 0; i < nctl; i++)
    {
        const Ctl &c = ctl[i];
        if (c.kind == KIND_STICK)
        {
            [[UIColor colorWithWhite:1 alpha:0.5] setStroke];
            UIBezierPath *base = [UIBezierPath bezierPathWithOvalInRect:CGRectMake(c.x - c.r, c.y - c.r, c.r * 2, c.r * 2)];
            base.lineWidth = 2;
            [base stroke];
            float tr = c.r * 0.45f, tx = c.x + stickX * c.r, ty = c.y + stickY * c.r;
            [[UIColor colorWithWhite:1 alpha:0.35] setFill];
            [[UIBezierPath bezierPathWithOvalInRect:CGRectMake(tx - tr, ty - tr, tr * 2, tr * 2)] fill];
            continue;
        }
        [[UIColor colorWithWhite:1 alpha:down[i] ? 0.5 : 0.18] setFill];
        [[UIColor colorWithWhite:1 alpha:0.5] setStroke];
        UIBezierPath *circle = [UIBezierPath bezierPathWithOvalInRect:CGRectMake(c.x - c.r, c.y - c.r, c.r * 2, c.r * 2)];
        circle.lineWidth = 2;
        [circle fill];
        [circle stroke];
        NSString *text = [NSString stringWithUTF8String:c.label];
        NSDictionary *attrs = @{NSFontAttributeName : [UIFont boldSystemFontOfSize:c.r * 0.8f],
                                NSForegroundColorAttributeName : [UIColor colorWithWhite:1 alpha:0.85]};
        CGSize size = [text sizeWithAttributes:attrs];
        [text drawAtPoint:CGPointMake(c.x - size.width / 2, c.y - size.height / 2) withAttributes:attrs];
    }
}

@end

// the virtual game controller the game's pad code finds like a real one (before the pads are listed)
void IOSTouchAttach()
{
    if (vpad)
        return;
    SDL_VirtualJoystickDesc desc;
    memset(&desc, 0, sizeof(desc));
    desc.version = SDL_VIRTUAL_JOYSTICK_DESC_VERSION;
    desc.type = SDL_JOYSTICK_TYPE_GAMECONTROLLER;
    desc.naxes = SDL_CONTROLLER_AXIS_MAX;
    desc.nbuttons = SDL_CONTROLLER_BUTTON_DPAD_RIGHT + 1;
    desc.name = "Touch controls";
    int device = SDL_JoystickAttachVirtualEx(&desc);
    if (device < 0 || !(vpad = SDL_JoystickOpen(device)))
    {
        fprintf(stderr, "touch controls: %s\n", SDL_GetError());
        return;
    }
    SDL_JoystickSetVirtualAxis(vpad, SDL_CONTROLLER_AXIS_TRIGGERLEFT, -32768);
    SDL_JoystickSetVirtualAxis(vpad, SDL_CONTROLLER_AXIS_TRIGGERRIGHT, -32768);
    fprintf(stderr, "touch controls: virtual pad attached\n");
}

// STEP1LOAD: SA-MP loading screen (libsamp: loadingscreen.jpg, fullscreen, until the class camera is set)
extern "C" void IOSLoadingHide();
static UIView *loadingView;
static int loadingDone = 0;

static void LoadingShow(UIWindow *win)
{
    if (loadingView || loadingDone)
        return;
    UIView *v = [[UIView alloc] initWithFrame:win.bounds];
    v.backgroundColor = [UIColor blackColor];
    v.userInteractionEnabled = NO;
    v.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    NSString *file = [[NSBundle mainBundle] pathForResource:@"loadingscreen" ofType:@"jpg"];
    UIImage *img = file ? [UIImage imageWithContentsOfFile:file] : nil;
    if (img)
    {
        UIImageView *iv = [[UIImageView alloc] initWithFrame:v.bounds];
        iv.image = img;
        iv.contentMode = UIViewContentModeScaleToFill;
        iv.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
        [v addSubview:iv];
    }
    fprintf(stderr, "loading screen: %s\n", img ? "image shown" : "loadingscreen.jpg is not in the app: black shown");
    loadingView = v;
    [win addSubview:v];
    // a connect that never finishes must not hide the game for ever
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(180 * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{ IOSLoadingHide(); });
}

extern "C" void IOSLoadingHide()
{
    dispatch_async(dispatch_get_main_queue(), ^{
        if (loadingDone)
            return;
        loadingDone = 1;
        UIView *v = loadingView;
        loadingView = nil;
        if (!v)
            return;
        [UIView animateWithDuration:0.35 animations:^{ v.alpha = 0; } completion:^(BOOL finished) { [v removeFromSuperview]; }];
        fprintf(stderr, "loading screen: hidden\n");
    });
}
static TouchView *touchView;

void IOSTouchShow(SDL_Window *sdlWindow)
{
    if (touchView || !sdlWindow)
        return;
    SDL_SysWMinfo info;
    SDL_VERSION(&info.version);
    if (!SDL_GetWindowWMInfo(sdlWindow, &info) || info.subsystem != SDL_SYSWM_UIKIT)
    {
        fprintf(stderr, "touch controls: no UIKit window: %s\n", SDL_GetError());
        return;
    }
    UIWindow *uiWindow = info.info.uikit.window;
    IOSTouchCfg();
    touchView = [[TouchView alloc] initWithFrame:uiWindow.bounds];
    [uiWindow addSubview:touchView];
    LoadingShow(uiWindow);
    fprintf(stderr, "touch controls: shown\n");
}
// ---- server dialogs (ShowPlayerDialog): a native card; the game thread polls the answer ----
static volatile int dlgDone = 0;
static int dlgOutId = 0, dlgOutButton = 0, dlgOutItem = -1;
static char dlgOutInput[256];
static UIView *dlgCard;

static NSString *DlgText(const char *c)
{
    if (!c)
        return @"";
    NSString *s = [NSString stringWithUTF8String:c];
    if (!s)
        s = [[NSString alloc] initWithBytes:c length:strlen(c) encoding:NSISOLatin1StringEncoding];
    if (!s)
        return @"";
    NSRegularExpression *re = [NSRegularExpression regularExpressionWithPattern:@"\\{[0-9A-Fa-f]{6}\\}" options:0 error:nil];
    return [re stringByReplacingMatchesInString:s options:0 range:NSMakeRange(0, s.length) withTemplate:@""];
}

@interface DlgCard : UIView <UITableViewDataSource, UITableViewDelegate>
- (instancetype)initWithId:(int)did style:(int)style title:(NSString *)title info:(NSString *)info b1:(NSString *)b1 b2:(NSString *)b2 frame:(CGRect)frame;
@end

@implementation DlgCard {
    int dialogId;
    int dialogStyle;
    NSMutableArray *rows;
    NSMutableArray *rawRows;
    UITextField *field;
    NSInteger sel;
}

- (instancetype)initWithId:(int)did style:(int)style title:(NSString *)title info:(NSString *)info b1:(NSString *)b1 b2:(NSString *)b2 frame:(CGRect)frame
{
    self = [super initWithFrame:frame];
    if (!self)
        return nil;
    dialogId = did;
    dialogStyle = style;
    sel = 0;
    BOOL isList = (style == 2 || style == 4 || style == 5);
    BOOL isInput = (style == 1 || style == 3);
    self.backgroundColor = [UIColor colorWithWhite:0.0 alpha:0.55];
    self.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    CGFloat w = MIN(560.0, frame.size.width - 40.0);
    CGFloat h = isInput ? MIN(200.0, frame.size.height - 16.0) : MIN(420.0, frame.size.height - 30.0);
    CGFloat y = isInput ? 8.0 : (frame.size.height - h) / 2.0;
    UIView *card = [[UIView alloc] initWithFrame:CGRectMake((frame.size.width - w) / 2.0, y, w, h)];
    card.backgroundColor = [UIColor colorWithRed:0.10 green:0.13 blue:0.20 alpha:0.97];
    card.layer.cornerRadius = 14.0;
    card.clipsToBounds = YES;
    [self addSubview:card];

    UILabel *tl = [[UILabel alloc] initWithFrame:CGRectMake(14, 8, w - 28, 28)];
    tl.text = title;
    tl.textColor = [UIColor colorWithRed:0.55 green:1.0 blue:0.35 alpha:1.0];
    tl.font = [UIFont boldSystemFontOfSize:18];
    [card addSubview:tl];

    CGFloat top = 42.0;
    CGFloat bottom = h - 56.0;
    if (isInput)
    {
        field = [[UITextField alloc] initWithFrame:CGRectMake(14, bottom - 36, w - 28, 34)];
        field.borderStyle = UITextBorderStyleRoundedRect;
        field.secureTextEntry = (style == 3);
        field.autocorrectionType = UITextAutocorrectionTypeNo;
        field.autocapitalizationType = UITextAutocapitalizationTypeNone;
        [card addSubview:field];
        bottom -= 42.0;
    }
    if (isList)
    {
        NSMutableArray *lines = [[info componentsSeparatedByString:@"\n"] mutableCopy];
        while (lines.count && [[lines lastObject] length] == 0)
            [lines removeLastObject];
        if (style == 5 && lines.count)
        {
            UILabel *hl = [[UILabel alloc] initWithFrame:CGRectMake(14, top, w - 28, 22)];
            hl.text = [lines[0] stringByReplacingOccurrencesOfString:@"\t" withString:@"    "];
            hl.textColor = [UIColor colorWithRed:1.0 green:0.9 blue:0.3 alpha:1.0];
            hl.font = [UIFont boldSystemFontOfSize:15];
            [card addSubview:hl];
            [lines removeObjectAtIndex:0];
            top += 24.0;
        }
        rows = [NSMutableArray array];
        rawRows = [lines mutableCopy];
        for (NSString *l in lines)
            [rows addObject:[l stringByReplacingOccurrencesOfString:@"\t" withString:@"    "]];
        UITableView *table = [[UITableView alloc] initWithFrame:CGRectMake(10, top, w - 20, bottom - top) style:UITableViewStylePlain];
        table.backgroundColor = [UIColor clearColor];
        table.dataSource = self;
        table.delegate = self;
        [card addSubview:table];
        if (rows.count)
            [table selectRowAtIndexPath:[NSIndexPath indexPathForRow:0 inSection:0] animated:NO scrollPosition:UITableViewScrollPositionNone];
    }
    else
    {
        UITextView *tv = [[UITextView alloc] initWithFrame:CGRectMake(10, top, w - 20, bottom - top)];
        tv.text = info;
        tv.editable = NO;
        tv.backgroundColor = [UIColor clearColor];
        tv.textColor = [UIColor whiteColor];
        tv.font = [UIFont systemFontOfSize:16];
        [card addSubview:tv];
    }

    BOOL two = (b2.length > 0);
    CGFloat bw = two ? (w - 42.0) / 2.0 : w - 28.0;
    UIButton *a = [UIButton buttonWithType:UIButtonTypeSystem];
    a.frame = CGRectMake(14, h - 46, bw, 38);
    [a setTitle:(b1.length ? b1 : @"OK") forState:UIControlStateNormal];
    a.tag = 1;
    a.backgroundColor = [UIColor colorWithRed:0.2 green:0.4 blue:0.9 alpha:1.0];
    [a setTitleColor:[UIColor whiteColor] forState:UIControlStateNormal];
    a.layer.cornerRadius = 10.0;
    [a addTarget:self action:@selector(tap:) forControlEvents:UIControlEventTouchUpInside];
    [card addSubview:a];
    if (two)
    {
        UIButton *b = [UIButton buttonWithType:UIButtonTypeSystem];
        b.frame = CGRectMake(28 + bw, h - 46, bw, 38);
        [b setTitle:b2 forState:UIControlStateNormal];
        b.tag = 0;
        b.backgroundColor = [UIColor colorWithWhite:0.3 alpha:1.0];
        [b setTitleColor:[UIColor whiteColor] forState:UIControlStateNormal];
        b.layer.cornerRadius = 10.0;
        [b addTarget:self action:@selector(tap:) forControlEvents:UIControlEventTouchUpInside];
        [card addSubview:b];
    }
    return self;
}

- (NSInteger)tableView:(UITableView *)t numberOfRowsInSection:(NSInteger)section
{
    return rows.count;
}

- (UITableViewCell *)tableView:(UITableView *)t cellForRowAtIndexPath:(NSIndexPath *)ip
{
    UITableViewCell *c = [t dequeueReusableCellWithIdentifier:@"d"];
    if (!c)
    {
        c = [[UITableViewCell alloc] initWithStyle:UITableViewCellStyleDefault reuseIdentifier:@"d"];
        c.backgroundColor = [UIColor clearColor];
        c.textLabel.textColor = [UIColor colorWithRed:0.55 green:1.0 blue:0.35 alpha:1.0];
        c.textLabel.font = [UIFont systemFontOfSize:16];
        UIView *bg = [[UIView alloc] init];
        bg.backgroundColor = [UIColor colorWithRed:0.2 green:0.35 blue:0.8 alpha:0.6];
        c.selectedBackgroundView = bg;
    }
    c.textLabel.text = rows[ip.row];
    return c;
}

- (void)tableView:(UITableView *)t didSelectRowAtIndexPath:(NSIndexPath *)ip
{
    sel = ip.row;
}

- (void)tap:(UIButton *)b
{
    BOOL isList = (dialogStyle == 2 || dialogStyle == 4 || dialogStyle == 5);
    int item = -1;
    NSString *in = @"";
    if (b.tag && isList)
    {
        if (sel < 0 || sel >= (NSInteger)rawRows.count)
            return;
        item = (int)sel;
        in = [[rawRows[sel] stringByReplacingOccurrencesOfString:@"\t" withString:@" "] stringByReplacingOccurrencesOfString:@"\r" withString:@""];
    }
    else if (b.tag && field)
        in = field.text;
    NSData *d = [(in ? in : @"") dataUsingEncoding:NSWindowsCP1252StringEncoding allowLossyConversion:YES];
    size_t n = MIN((size_t)d.length, sizeof(dlgOutInput) - 1);
    if (n)
        memcpy(dlgOutInput, d.bytes, n);
    dlgOutInput[n] = 0;
    dlgOutId = dialogId;
    dlgOutButton = (int)b.tag;
    dlgOutItem = item;
    __sync_synchronize();
    dlgDone = 1;
    if (dlgCard == self)
        dlgCard = nil;
    [self removeFromSuperview];
}
@end

extern "C" void IOSDialogShow(int did, int style, const char *title, const char *info, const char *b1, const char *b2)
{
    NSString *t = DlgText(title), *i = DlgText(info), *x = DlgText(b1), *y = DlgText(b2);
    dispatch_async(dispatch_get_main_queue(), ^{
        UIWindow *win = touchView.window;
        if (!win)
            return;
        if (dlgCard)
            [dlgCard removeFromSuperview];
        dlgDone = 0;
        dlgCard = [[DlgCard alloc] initWithId:did style:style title:t info:i b1:x b2:y frame:win.bounds];
        [win addSubview:dlgCard];
    });
}

extern "C" int IOSDialogTake(int *did, int *button, int *item, char *input, int cap)
{
    if (!dlgDone)
        return 0;
    __sync_synchronize();
    *did = dlgOutId;
    *button = dlgOutButton;
    *item = dlgOutItem;
    strlcpy(input, dlgOutInput, (size_t)cap);
    dlgDone = 0;
    return 1;
}
// chat input and the T button (UIKit, main thread only)
static UIButton *hudBtn;
static UITextField *hudField;
static volatile int hudSendReady = 0;
static char hudSend[129];

static void HudBytes(NSString *s, char *out, size_t cap)
{
    NSData *d = [(s ? s : @"") dataUsingEncoding:NSWindowsCP1252StringEncoding allowLossyConversion:YES];
    size_t n = MIN((size_t)d.length, cap - 1);
    if (n)
        memcpy(out, d.bytes, n);
    out[n] = 0;
}

// STEP_NATIVE_CHAT: CoreText only rasterises the glyphs; the game draws them (SampGame.inc). CP1252 characters 32..255,
// 16 per row, 14 rows; with outline > 0 the same 14 rows follow again as the black-outline shape.
extern "C" int IOSFontAtlas(int symbol, int px, int outline, unsigned char **rgba, int *aw, int *ah, int *cw, int *ch, int *pad, float *adv)
{
    CTFontRef base = NULL;
    if (symbol)
    {
        const char *paths[] = { "gtaweap3.ttf", "GTAWEAP3.TTF", "fonts/gtaweap3.ttf" };
        for (int i = 0; i < 3 && !base; i++)
        {
            CFURLRef url = CFURLCreateFromFileSystemRepresentation(NULL, (const UInt8 *)paths[i], (CFIndex)strlen(paths[i]), false);
            CGDataProviderRef dp = url ? CGDataProviderCreateWithURL(url) : NULL;
            CGFontRef cg = dp ? CGFontCreateWithDataProvider(dp) : NULL;
            if (cg)
            {
                base = CTFontCreateWithGraphicsFont(cg, px, NULL, NULL);
                CGFontRelease(cg);
            }
            if (dp) CGDataProviderRelease(dp);
            if (url) CFRelease(url);
        }
    }
    else
        base = CTFontCreateWithName(CFSTR("Arial-BoldMT"), px, NULL);
    if (!base) return 0;
    // a D3DX font height is the cell height (ascent + descent), not the point size
    CGFloat cell = CTFontGetAscent(base) + CTFontGetDescent(base);
    CTFontRef font = CTFontCreateCopyWithAttributes(base, cell > 0 ? px * (CGFloat)px / cell : px, NULL, NULL);
    CFRelease(base);
    CGFloat ascent = CTFontGetAscent(font);

    CGGlyph glyphs[256] = { 0 };
    float widest = (float)px;
    for (int c = 0; c < 256; c++)
    {
        adv[c] = 0.0f;
        if (c < 32) continue;
        unsigned char byte = (unsigned char)c;
        UniChar u = 0;
        CFStringRef s = CFStringCreateWithBytes(NULL, &byte, 1, kCFStringEncodingWindowsLatin1, false);
        if (s)
        {
            if (CFStringGetLength(s) == 1) u = CFStringGetCharacterAtIndex(s, 0);
            CFRelease(s);
        }
        UniChar sym = (UniChar)(0xF000 + c);  // symbol fonts map their characters here
        bool found = symbol && CTFontGetGlyphsForCharacters(font, &sym, &glyphs[c], 1);
        if (!found && u) found = CTFontGetGlyphsForCharacters(font, &u, &glyphs[c], 1);
        if (!found) { glyphs[c] = 0; continue; }
        CGSize size;
        CTFontGetAdvancesForGlyphs(font, kCTFontOrientationHorizontal, &glyphs[c], &size, 1);
        adv[c] = (float)size.width;
        if (adv[c] > widest) widest = adv[c];
    }
    *pad = outline + 2;
    *cw = (int)ceilf(widest) + *pad * 2;
    *ch = px + *pad * 2;
    int blocks = outline > 0 ? 2 : 1, W = 64, H = 64;
    while (W < *cw * 16) W *= 2;
    while (H < *ch * 14 * blocks) H *= 2;
    unsigned char *mask = (unsigned char *)calloc((size_t)W * H, 1);
    unsigned char *out = (unsigned char *)malloc((size_t)W * H * 4);
    CGContextRef ctx = mask ? CGBitmapContextCreate(mask, W, H, 8, W, NULL, (CGBitmapInfo)kCGImageAlphaOnly) : NULL;
    if (!ctx || !out)
    {
        if (ctx) CGContextRelease(ctx);
        free(mask);
        free(out);
        CFRelease(font);
        return 0;
    }
    CGContextSetGrayFillColor(ctx, 1.0, 1.0);
    const int off[4][2] = { { 0, outline }, { 0, -outline }, { outline, 0 }, { -outline, 0 } };
    for (int block = 0; block < blocks; block++)
        for (int c = 32; c < 256; c++)
        {
            if (!glyphs[c]) continue;
            int cx = ((c - 32) % 16) * *cw + *pad, cy = ((c - 32) / 16 + block * 14) * *ch + *pad;
            for (int i = 0; i < (block ? 4 : 1); i++)
            {
                CGPoint at = CGPointMake(cx + (block ? off[i][0] : 0), H - (cy + ascent) + (block ? off[i][1] : 0));
                CTFontDrawGlyphs(font, &glyphs[c], &at, 1, ctx);
            }
        }
    CGContextRelease(ctx);
    CFRelease(font);
    for (size_t i = 0; i < (size_t)W * H; i++)
    {
        out[i * 4] = out[i * 4 + 1] = out[i * 4 + 2] = 255;
        out[i * 4 + 3] = mask[i];
    }
    free(mask);
    *rgba = out;
    *aw = W;
    *ah = H;
    return 1;
}

// the iOS keyboard needs a text field; it stays off screen and the game draws the input line (main thread writes, game reads)
static char hudTyped[129];
static volatile int hudTyping = 0;
extern "C" int IOSChatInput(char *out, int cap)
{
    strlcpy(out, hudTyped, (size_t)cap);
    return hudTyping;
}

@interface SampHudInput : NSObject <UITextFieldDelegate>
@end
@implementation SampHudInput
- (void)toggle
{
    if (hudField.isFirstResponder)
        [hudField resignFirstResponder];
    else
        [hudField becomeFirstResponder];
}
- (void)changed:(UITextField *)f
{
    HudBytes(f.text, hudTyped, sizeof(hudTyped));
    if (f.text.length > 128)
        f.text = [f.text substringToIndex:128];
}
- (void)textFieldDidBeginEditing:(UITextField *)f
{
    hudTyping = 1;
}
- (void)textFieldDidEndEditing:(UITextField *)f
{
    hudTyping = 0;
}
- (BOOL)textFieldShouldReturn:(UITextField *)f
{
    if (f.text.length)
    {
        if (hudSendReady)
            return NO;
        HudBytes(f.text, hudSend, sizeof(hudSend));
        __sync_synchronize();
        hudSendReady = 1;
        f.text = @"";
        hudTyped[0] = 0;
    }
    [f resignFirstResponder];
    return NO;
}
@end
static SampHudInput *hudInput;

static BOOL HudBuild()
{
    if (hudField)
        return YES;
    UIWindow *win = touchView.window;
    if (!win)
        return NO;
    CGFloat w = win.bounds.size.width, h = win.bounds.size.height;
    hudInput = [[SampHudInput alloc] init];
    hudBtn = [UIButton buttonWithType:UIButtonTypeSystem];
    hudBtn.frame = CGRectMake(w * 0.38 - 20, h * 0.89 - 20, 40, 40);
    [hudBtn setTitle:@"T" forState:UIControlStateNormal];
    [hudBtn setTitleColor:[UIColor whiteColor] forState:UIControlStateNormal];
    hudBtn.backgroundColor = [UIColor colorWithWhite:1 alpha:0.22];
    hudBtn.layer.cornerRadius = 20;
    [hudBtn addTarget:hudInput action:@selector(toggle) forControlEvents:UIControlEventTouchUpInside];
    hudField = [[UITextField alloc] initWithFrame:CGRectMake(-2000, 0, 200, 36)];
    hudField.autocorrectionType = UITextAutocorrectionTypeNo;
    hudField.autocapitalizationType = UITextAutocapitalizationTypeNone;
    hudField.returnKeyType = UIReturnKeySend;
    hudField.delegate = hudInput;
    [hudField addTarget:hudInput action:@selector(changed:) forControlEvents:UIControlEventEditingChanged];
    for (UIView *v in @[ hudBtn, hudField ])
        [win insertSubview:v aboveSubview:touchView];
    return YES;
}

extern "C" void IOSHudEnsure()
{
    dispatch_async(dispatch_get_main_queue(), ^{ HudBuild(); });
}

extern "C" int IOSHudTakeInput(char *out, int cap)
{
    if (!hudSendReady)
        return 0;
    __sync_synchronize();
    strlcpy(out, hudSend, (size_t)cap);
    __sync_synchronize();
    hudSendReady = 0;
    return 1;
}

extern "C" void IOSDialogHide()
{
    dispatch_async(dispatch_get_main_queue(), ^{
        [dlgCard removeFromSuperview];
        dlgCard = nil;
        dlgDone = 0;
    });
}

// STEP_MENU_V1 SA-MP menu panel (UIKit, main thread only). Model: libsamp runtime_bridge.c menu_compat_* (6786-7100): up to 12 rows and 2 columns, a row is
// selectable only when the menu's interaction is on and that row is enabled, the first selectable row starts selected, Select sends the row, Cancel quits.
// libsamp's GTA panel gives the second column the first column's width, so both columns are the same width here.
static volatile int menuDone = 0, menuOutAction = 0, menuOutRow = -1;
static UIView *menuCard;

@interface MenuCard : UIView <UITableViewDataSource, UITableViewDelegate>
- (instancetype)initWithTitle:(NSString *)title columns:(int)cols interaction:(int)inter hdr0:(NSString *)h0 hdr1:(NSString *)h1 rows:(NSArray *)cells enabled:(NSArray *)en frame:(CGRect)frame;
@end

@implementation MenuCard {
    int ncols;
    int interactive;
    NSArray *data;
    NSArray *enabledRows;
    NSInteger sel;
}

- (instancetype)initWithTitle:(NSString *)title columns:(int)cols interaction:(int)inter hdr0:(NSString *)h0 hdr1:(NSString *)h1 rows:(NSArray *)cells enabled:(NSArray *)en frame:(CGRect)frame
{
    self = [super initWithFrame:frame];
    if (!self)
        return nil;
    ncols = cols == 2 ? 2 : 1;
    interactive = inter;
    data = cells;
    enabledRows = en;
    sel = -1;
    for (NSInteger i = 0; i < (NSInteger)cells.count; i++)
        if (inter && [en[i] boolValue])
        {
            sel = i;
            break;
        }
    self.backgroundColor = [UIColor colorWithWhite:0.0 alpha:0.35];
    self.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    BOOL hdr = (h0.length || h1.length);
    CGFloat w = MIN(520.0, frame.size.width - 40.0);
    CGFloat rowsH = 40.0 * MAX((NSInteger)cells.count, (NSInteger)1);
    CGFloat h = MIN(frame.size.height - 30.0, 42.0 + (hdr ? 26.0 : 0.0) + rowsH + 56.0);
    UIView *card = [[UIView alloc] initWithFrame:CGRectMake((frame.size.width - w) / 2.0, (frame.size.height - h) / 2.0, w, h)];
    card.backgroundColor = [UIColor colorWithRed:0.10 green:0.13 blue:0.20 alpha:0.97];
    card.layer.cornerRadius = 14.0;
    card.clipsToBounds = YES;
    [self addSubview:card];

    UILabel *tl = [[UILabel alloc] initWithFrame:CGRectMake(14, 8, w - 28, 28)];
    tl.text = title;
    tl.textColor = [UIColor colorWithRed:0.55 green:1.0 blue:0.35 alpha:1.0];
    tl.font = [UIFont boldSystemFontOfSize:18];
    [card addSubview:tl];

    CGFloat top = 42.0;
    CGFloat cw = (w - 40.0) / ncols;
    if (hdr)
    {
        for (int c = 0; c < ncols; c++)
        {
            UILabel *hl = [[UILabel alloc] initWithFrame:CGRectMake(20 + c * cw, top, cw, 22)];
            hl.text = c == 0 ? h0 : h1;
            hl.textColor = [UIColor colorWithRed:1.0 green:0.9 blue:0.3 alpha:1.0];
            hl.font = [UIFont boldSystemFontOfSize:15];
            [card addSubview:hl];
        }
        top += 26.0;
    }
    UITableView *table = [[UITableView alloc] initWithFrame:CGRectMake(10, top, w - 20, h - 56.0 - top) style:UITableViewStylePlain];
    table.backgroundColor = [UIColor clearColor];
    table.rowHeight = 40.0;
    table.dataSource = self;
    table.delegate = self;
    [card addSubview:table];
    if (sel >= 0)
        [table selectRowAtIndexPath:[NSIndexPath indexPathForRow:sel inSection:0] animated:NO scrollPosition:UITableViewScrollPositionNone];

    CGFloat bw = inter ? (w - 42.0) / 2.0 : w - 28.0;
    if (inter)
    {
        UIButton *a = [UIButton buttonWithType:UIButtonTypeSystem];
        a.frame = CGRectMake(14, h - 46, bw, 38);
        [a setTitle:@"Select" forState:UIControlStateNormal];
        a.tag = 1;
        a.backgroundColor = [UIColor colorWithRed:0.2 green:0.4 blue:0.9 alpha:1.0];
        [a setTitleColor:[UIColor whiteColor] forState:UIControlStateNormal];
        a.layer.cornerRadius = 10.0;
        [a addTarget:self action:@selector(tap:) forControlEvents:UIControlEventTouchUpInside];
        [card addSubview:a];
    }
    UIButton *b = [UIButton buttonWithType:UIButtonTypeSystem];
    b.frame = CGRectMake(inter ? 28 + bw : 14, h - 46, bw, 38);
    [b setTitle:inter ? @"Cancel" : @"Close" forState:UIControlStateNormal];
    b.tag = 2;
    b.backgroundColor = [UIColor colorWithWhite:0.3 alpha:1.0];
    [b setTitleColor:[UIColor whiteColor] forState:UIControlStateNormal];
    b.layer.cornerRadius = 10.0;
    [b addTarget:self action:@selector(tap:) forControlEvents:UIControlEventTouchUpInside];
    [card addSubview:b];
    return self;
}

- (NSInteger)tableView:(UITableView *)t numberOfRowsInSection:(NSInteger)section
{
    return data.count;
}

- (UITableViewCell *)tableView:(UITableView *)t cellForRowAtIndexPath:(NSIndexPath *)ip
{
    UITableViewCell *c = [t dequeueReusableCellWithIdentifier:@"m"];
    CGFloat cw = (t.bounds.size.width - 20.0) / ncols;
    if (!c)
    {
        c = [[UITableViewCell alloc] initWithStyle:UITableViewCellStyleDefault reuseIdentifier:@"m"];
        c.backgroundColor = [UIColor clearColor];
        UIView *bg = [[UIView alloc] init];
        bg.backgroundColor = [UIColor colorWithRed:0.2 green:0.35 blue:0.8 alpha:0.6];
        c.selectedBackgroundView = bg;
        for (int k = 0; k < 2; k++)
        {
            UILabel *l = [[UILabel alloc] init];
            l.tag = 10 + k;
            l.font = [UIFont systemFontOfSize:16];
            [c.contentView addSubview:l];
        }
    }
    BOOL ok = interactive && [enabledRows[ip.row] boolValue];
    for (int k = 0; k < 2; k++)
    {
        UILabel *l = (UILabel *)[c.contentView viewWithTag:10 + k];
        l.frame = CGRectMake(10 + k * cw, 0, cw - 6, 40);
        l.hidden = k >= ncols;
        l.text = data[ip.row][k];
        l.textColor = ok ? [UIColor colorWithRed:0.55 green:1.0 blue:0.35 alpha:1.0] : [UIColor colorWithWhite:0.5 alpha:1.0];
    }
    return c;
}

- (NSIndexPath *)tableView:(UITableView *)t willSelectRowAtIndexPath:(NSIndexPath *)ip
{
    return (interactive && [enabledRows[ip.row] boolValue]) ? ip : nil;
}

- (void)tableView:(UITableView *)t didSelectRowAtIndexPath:(NSIndexPath *)ip
{
    sel = ip.row;
}

- (void)tap:(UIButton *)b
{
    if (b.tag == 1 && sel < 0)
        return;
    menuOutAction = (int)b.tag;
    menuOutRow = b.tag == 1 ? (int)sel : -1;
    __sync_synchronize();
    menuDone = 1;
    if (menuCard == self)
        menuCard = nil;
    [self removeFromSuperview];
}
@end

// cells holds rows * 2 * 32 bytes ([row][column][32]); enabled holds one byte per row
extern "C" void IOSMenuShow(int menuId, const char *title, int columns, int interaction, const char *hdr0, const char *hdr1, int rows, const char *cells, const unsigned char *enabled)
{
    NSString *t = DlgText(title), *h0 = DlgText(hdr0), *h1 = DlgText(hdr1);
    NSMutableArray *cs = [NSMutableArray array], *en = [NSMutableArray array];
    for (int r = 0; r < rows && r < 12; r++)
    {
        char a[33], b[33];
        memcpy(a, cells + (r * 2) * 32, 32);
        memcpy(b, cells + (r * 2 + 1) * 32, 32);
        a[32] = b[32] = 0;
        [cs addObject:@[ DlgText(a), DlgText(b) ]];
        [en addObject:@(enabled[r] ? 1 : 0)];
    }
    dispatch_async(dispatch_get_main_queue(), ^{
        UIWindow *win = touchView.window;
        if (!win)
            return;
        if (menuCard)
            [menuCard removeFromSuperview];
        menuDone = 0;
        menuCard = [[MenuCard alloc] initWithTitle:t columns:columns interaction:interaction hdr0:h0 hdr1:h1 rows:cs enabled:en frame:win.bounds];
        [win addSubview:menuCard];
    });
}

extern "C" void IOSMenuHide()
{
    dispatch_async(dispatch_get_main_queue(), ^{
        [menuCard removeFromSuperview];
        menuCard = nil;
        menuDone = 0;
    });
}

extern "C" int IOSMenuTake(int *action, int *row)
{
    if (!menuDone)
        return 0;
    __sync_synchronize();
    *action = menuOutAction;
    *row = menuOutRow;
    menuDone = 0;
    return 1;
}
