// The app, its one window, the glass behind it, and the wait for whatever happens next. All else is drawn by the web view that fills the window.
static BOOL leaving, commandsIn; static dispatch_source_t commandsFrom; static NSView *glassy, *frosty, *ground_;
static NSInteger deskWith(NSWindow *w); static void deskSeen(void); static void frameSoon(void); static void carriedAbout(void); static void jellyAbout(void); static BOOL secretWin; static void litOut(void); static void litAgain(void); static void forEvent(NSEvent *e, void (NS_NOESCAPE ^f)(void));
@interface TinyApp : NSObject <NSApplicationDelegate, NSWindowDelegate> @end
@implementation TinyApp
// Blood ends the program itself, once all is kept. So the Mac is told no, and the wait ends.
- (void)go { leaving = YES; wakeUp(); }
- (NSApplicationTerminateReply)applicationShouldTerminate:(NSApplication *)a { if (mayQuit()) [self go]; return NSTerminateCancel; }
- (void)cmdQuit:(id)x { if (mayQuit()) [self go]; }
- (BOOL)applicationShouldHandleReopen:(NSApplication *)a hasVisibleWindows:(BOOL)f { return YES; }
// Our toolbar is empty and only there for the place of the three buttons. In full screen the Mac would lay it over the page as a grey strip.
- (NSApplicationPresentationOptions)window:(NSWindow *)w willUseFullScreenPresentationOptions:(NSApplicationPresentationOptions)o { return o | NSApplicationPresentationAutoHideToolbar | NSApplicationPresentationAutoHideMenuBar; }
// With the last window the browser ends. Another one is closed by Blood, which has its tabs.
- (BOOL)windowShouldClose:(NSWindow *)w { if (oneDesk()) { if (mayQuit()) [self go]; } else atDesk(deskWith(w), ^{ tell(@{ @"k": @"closewin" }); }); return NO; }
- (void)windowDidMove:(NSNotification *)n { atDesk(deskWith(n.object), ^{ frameSoon(); if ([n.name isEqual:NSWindowDidMoveNotification]) { carriedAbout(); jellyAbout(); } }); }
- (void)windowDidResize:(NSNotification *)n { [self windowDidMove:n]; }
- (void)windowDidMiniaturize:(NSNotification *)n { [self windowDidMove:n]; }
- (void)windowDidDeminiaturize:(NSNotification *)n { [self windowDidMove:n]; }
- (void)windowDidEnterFullScreen:(NSNotification *)n { [self windowDidMove:n]; }
- (void)windowDidExitFullScreen:(NSNotification *)n { [self windowDidMove:n]; }
- (void)windowDidBecomeKey:(NSNotification *)n { atDesk(deskWith(n.object), ^{ deskSeen(); litAgain(); }); }
- (void)windowDidResignKey:(NSNotification *)n { atDesk(deskWith(n.object), ^{ litOut(); }); }
@end
static TinyApp *app_;
static NSMenu *menuIn(NSMenu *bar, NSString *t) { NSMenuItem *i = [NSMenuItem new]; i.submenu = [[NSMenu alloc] initWithTitle:t]; [bar addItem:i]; return i.submenu; }
static void put_(NSMenu *m, NSString *t, SEL s, NSString *k, NSEventModifierFlags f) { [m addItemWithTitle:t action:s keyEquivalent:k].keyEquivalentModifierMask = f; }
// What every Mac app has. fillMenus puts the rest in between.
static void firstMenus(void) {
    NSMenu *bar = [NSMenu new]; NSEventModifierFlags C = NSEventModifierFlagCommand, S = NSEventModifierFlagShift, O = NSEventModifierFlagOption; NSMenu *a = menuIn(bar, @"Theseus"), *e = menuIn(bar, @"Edit"), *v = menuIn(bar, @"View"), *w = menuIn(bar, @"Window");
    put_(a, @"Hide Theseus", @selector(hide:), @"h", C); put_(a, @"Hide Others", @selector(hideOtherApplications:), @"h", C | O); put_(a, @"Show All", @selector(unhideAllApplications:), @"", 0); [a addItem:NSMenuItem.separatorItem]; put_(a, @"Quit Theseus", @selector(cmdQuit:), @"q", C); a.itemArray.lastObject.target = app_;
    put_(e, @"Undo", @selector(undo:), @"z", C); put_(e, @"Redo", @selector(redo:), @"z", C | S); [e addItem:NSMenuItem.separatorItem]; put_(e, @"Cut", @selector(cut:), @"x", C); put_(e, @"Copy", @selector(copy:), @"c", C); put_(e, @"Paste", @selector(paste:), @"v", C); put_(e, @"Select All", @selector(selectAll:), @"a", C);
    put_(v, @"Enter Full Screen", @selector(toggleFullScreen:), @"f", C | NSEventModifierFlagControl); put_(w, @"Minimize", @selector(performMiniaturize:), @"m", C); put_(w, @"Zoom", @selector(performZoom:), @"", 0); put_(w, @"Close", @selector(performClose:), @"w", C); NSApp.mainMenu = bar; NSApp.windowsMenu = w;
}
static void startApp(void) {
    [NSApplication sharedApplication]; NSWindow.allowsAutomaticWindowTabbing = NO; [NSApp setActivationPolicy:NSApplicationActivationPolicyRegular]; app_ = [TinyApp new]; NSApp.delegate = app_; firstMenus(); [NSApp finishLaunching];
}
static void openWindow(void) {
    NSRect r = NSMakeRect(0, 0, 1360, 880); NSWindow *w = [[NSWindow alloc] initWithContentRect:r styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable | NSWindowStyleMaskMiniaturizable | NSWindowStyleMaskResizable | NSWindowStyleMaskFullSizeContentView backing:NSBackingStoreBuffered defer:NO];
    w.collectionBehavior |= NSWindowCollectionBehaviorFullScreenPrimary; w.titlebarAppearsTransparent = YES; w.titleVisibility = NSWindowTitleHidden; NSToolbar *t = [[NSToolbar alloc] initWithIdentifier:@"theseus"]; t.displayMode = NSToolbarDisplayModeIconOnly; w.titlebarSeparatorStyle = NSTitlebarSeparatorStyleNone; w.toolbarStyle = NSWindowToolbarStyleUnified; w.toolbar = t; [w setContentSize:r.size];
    w.contentMinSize = NSMakeSize(720, 480); w.acceptsMouseMovedEvents = YES; w.releasedWhenClosed = NO; w.title = @"Theseus"; w.opaque = NO; w.backgroundColor = NSColor.clearColor; w.delegate = app_; [w center]; NSView *root = [[NSView alloc] initWithFrame:r]; root.wantsLayer = YES; w.contentView = root;
    ground_ = [[NSView alloc] initWithFrame:r]; ground_.wantsLayer = YES; ground_.autoresizingMask = NSViewWidthSizable | NSViewHeightSizable; [root addSubview:ground_]; window = w; [w makeKeyAndOrderFront:nil]; [NSApp activateIgnoringOtherApps:YES];
}
// The sign of a private window, beside its three buttons. It is drawn here and not by the interface, which every look and feature can change: whatever they do,
// a private window says that it is one. The interface only says which of three places has room, and leaves it free.
@interface TinySign : NSView @property (copy) NSString *spot; @end
@implementation TinySign
- (NSView *)hitTest:(NSPoint)p { return nil; }
- (BOOL)isFlipped { return YES; }
@end
static TinySign *signOf(NSWindow *w) { for (NSView *v in w.contentView.superview.subviews) if ([v isKindOfClass:TinySign.class]) return (id)v; return nil; }
static void signAt(NSString *spot) {
    NSView *in = window.contentView.superview; TinySign *s = signOf(window); if (!secretWin || !in) { [s removeFromSuperview]; return; } if (![@[@"small", @"below"] containsObject:spot ?: @""]) spot = @"wide";
    if (!s) {
        s = [[TinySign alloc] initWithFrame:NSZeroRect]; s.wantsLayer = YES; s.layer.backgroundColor = [NSColor colorWithSRGBRed:.42 green:.25 blue:.84 alpha:1].CGColor; s.layer.cornerRadius = 12; s.layer.cornerCurve = kCACornerCurveContinuous; s.accessibilityElement = YES; s.accessibilityRole = NSAccessibilityStaticTextRole; s.accessibilityLabel = @"Private window"; s.accessibilityValue = @"Private window";
        NSImageView *i = [NSImageView imageViewWithImage:[NSImage imageWithSystemSymbolName:@"eye.slash.fill" accessibilityDescription:nil]]; i.contentTintColor = NSColor.whiteColor; i.symbolConfiguration = [NSImageSymbolConfiguration configurationWithPointSize:11.5 weight:NSFontWeightSemibold]; NSTextField *t = [NSTextField labelWithString:@"Private"]; t.font = [NSFont systemFontOfSize:12 weight:NSFontWeightSemibold]; t.textColor = NSColor.whiteColor; [s addSubview:i]; [s addSubview:t];
    }
    // On top of all, also of what was put there since.
    [in addSubview:s positioned:NSWindowAbove relativeTo:nil]; s.spot = spot; NSView *i = s.subviews[0], *t = s.subviews[1]; BOOL small = [spot isEqual:@"small"], below = [spot isEqual:@"below"]; NSButton *z = [window standardWindowButton:NSWindowZoomButton]; NSRect r = z ? [in convertRect:z.bounds fromView:z] : NSMakeRect(54, in.bounds.size.height - 29, 14, 14); BOOL away = z.hidden; CGFloat w = small ? 28 : below ? 74 : 86, x = below ? 7 : away ? 10 : MAX(72, NSMaxX(r) + 9), mid = in.isFlipped ? NSMidY(r) : in.bounds.size.height - NSMidY(r), y = below ? mid + 15 : mid - 12;
    s.frame = NSMakeRect(x, in.isFlipped ? y : in.bounds.size.height - y - 24, w, 24); s.autoresizingMask = NSViewMaxXMargin | (in.isFlipped ? NSViewMaxYMargin : NSViewMinYMargin); t.hidden = small; i.frame = NSMakeRect(small ? 5 : below ? 5 : 8, 4, 18, 16); t.frame = NSMakeRect(below ? 24 : 29, 4, 52, 16);
}
// The buttons were hidden, or came back: it moves up, or makes way.
static void signAgain(void) { if (secretWin) signAt(signOf(window).spot); }
static NSView *behind(NSVisualEffectMaterial m) { NSVisualEffectView *v = [[NSVisualEffectView alloc] initWithFrame:window.contentView.bounds]; v.material = m; v.blendingMode = NSVisualEffectBlendingModeBehindWindow; v.state = NSVisualEffectStateActive; return v; }
// The Mac's own glass behind the whole window, with frost below it, each as strong as is asked for. Without either the window has a plain ground.
void tiny_glass(double much, double frost, int clear, int dark) { @autoreleasepool {
    much = MAX(0, MIN(1, much)); frost = MAX(0, MIN(1, frost)); NSView *root = window.contentView; BOOL g = much > .002, f = frost > .002; NSAutoresizingMaskOptions all = NSViewWidthSizable | NSViewHeightSizable;
    if (f && !frosty) { frosty = behind(NSVisualEffectMaterialHUDWindow); frosty.autoresizingMask = all; [root addSubview:frosty positioned:NSWindowAbove relativeTo:ground_]; }
    if (g && !glassy) { Class c = NSClassFromString(@"NSGlassEffectView"); glassy = c ? [[c alloc] initWithFrame:root.bounds] : behind(NSVisualEffectMaterialPopover); glassy.autoresizingMask = all; [root addSubview:glassy positioned:NSWindowAbove relativeTo:frosty ?: ground_]; }
    window.appearance = [NSAppearance appearanceNamed:dark ? NSAppearanceNameDarkAqua : NSAppearanceNameAqua]; NSAppearance *lively = [NSAppearance appearanceNamed:dark ? NSAppearanceNameVibrantDark : NSAppearanceNameVibrantLight]; frosty.appearance = lively; glassy.appearance = lively; frosty.alphaValue = frost; frosty.hidden = !f; glassy.alphaValue = much; glassy.hidden = !g; if ([glassy respondsToSelector:NSSelectorFromString(@"setStyle:")]) [glassy setValue:@(clear ? 1 : 0) forKey:@"style"]; if ([glassy respondsToSelector:NSSelectorFromString(@"setCornerRadius:")]) [glassy setValue:@0 forKey:@"cornerRadius"];
    ground_.hidden = g || f; ground_.layer.backgroundColor = [NSColor colorWithSRGBRed:dark ? .086 : .925 green:dark ? .086 : .925 blue:dark ? .094 : .925 alpha:1].CGColor; [window invalidateShadow]; } }
// Waits until there is something for Blood, or so many milliseconds. What concerns only the Mac, such as each move of the mouse, is dealt with here.
// 1: something was told, 2: a command came in, 4: it is time to go.
int tiny_wait(long ms, int hears) {
    if (hears && !commandsFrom) { commandsFrom = dispatch_source_create(DISPATCH_SOURCE_TYPE_READ, 0, 0, dispatch_get_main_queue()); dispatch_source_set_event_handler(commandsFrom, ^{ if (commandsIn) return; commandsIn = YES; dispatch_suspend(commandsFrom); wakeUp(); }); dispatch_resume(commandsFrom); } else if (commandsIn) { commandsIn = NO; dispatch_resume(commandsFrom); }
    NSDate *till = [NSDate dateWithTimeIntervalSinceNow:ms / 1000.]; for (;;) @autoreleasepool {
        BOOL some = news.count || commandsIn || leaving; NSEvent *e = [NSApp nextEventMatchingMask:NSEventMaskAny untilDate:some ? NSDate.distantPast : till inMode:NSDefaultRunLoopMode dequeue:YES]; if (e && e.type != NSEventTypeApplicationDefined) { forEvent(e, ^{ [NSApp sendEvent:e]; }); [NSApp updateWindows]; }
        some = news.count || commandsIn || leaving; if (some || till.timeIntervalSinceNow <= 0) return (news.count ? 1 : 0) | (commandsIn ? 2 : 0) | (leaving ? 4 : 0); }
}
