// Several windows. All that belongs to one is named here once. The window at hand has it in the variables that everything else uses, and those of the
// others lie in records of their own. So before anything is done for a window it is turned to: what is at hand is laid away, and its own is taken up.
// Something new that is remembered goes into this list, or, when it is there for all windows, into the one in tiny/windows.mjs, which looks after it.
#define OF_A_WINDOW \
    X(window) X(views) X(front) X(place) X(placed) X(placedFor) X(placeFlat) X(besides) X(covered) X(onlySays) X(boxAt) X(saysAt) X(faceUp) X(grabs) \
    X(appFront) X(appHere) X(appFrontAt) X(peeked) X(dim) X(pressed) X(lastHand) X(readTurn) X(lightsBy) X(glassy) X(frosty) X(ground_) \
    X(questions) X(clip) X(toast) X(toastThread) X(noted) X(notes) X(noteLater) X(noteOver) X(noteKey) X(offer) X(offeredAt) X(offeredTo) X(mineKind) X(filler) \
    X(applets) X(combos) X(lines) X(menuPlan) X(faceTurn) X(hushed) X(takesBack) X(frameDue) X(frameWas) X(secretWin)
@interface TinyDesk : NSObject {
@public
#define X(n) __typeof__(n) n;
    OF_A_WINDOW
#undef X
} @end
@implementation TinyDesk
- (instancetype)init { if ((self = [super init])) appFront = appHere = @""; return self; }
@end
// Those that are not at hand, by the numbers of their windows. The first window is 1.
static NSMutableDictionary<NSNumber *, TinyDesk *> *desks;
static void changeWith(TinyDesk *d) {
#define X(n) { __typeof__(n) was = n; n = d->n; d->n = was; }
    OF_A_WINDOW
#undef X
}
static void turnTo(NSInteger nr) {
    if (nr == deskNow || nr < 1) return; desks = desks ?: [NSMutableDictionary new]; TinyDesk *d = desks[@(nr)] ?: [TinyDesk new]; [desks removeObjectForKey:@(nr)]; changeWith(d); if (d->window) desks[@(deskNow)] = d; deskNow = nr; // One that has no window any more isn't kept.
}
static BOOL deskThere(NSInteger nr) { return nr == deskNow || desks[@(nr)]; }
static NSArray<NSNumber *> *deskNumbers(void) { return [@[@(deskNow)] arrayByAddingObjectsFromArray:desks.allKeys]; }
static BOOL deskSecret(NSInteger nr) { return nr == deskNow ? secretWin : desks[@(nr)] && desks[@(nr)]->secretWin; }
static WKWebView *anyView(NSNumber *nr) { WKWebView *w = views[nr]; if (!w) for (TinyDesk *t in desks.allValues) if ((w = t->views[nr])) break; return w; }
// A question that was asked in another window comes to the one at hand.
static TinyAsk *fetchAsk(NSString *tag) { for (TinyDesk *t in desks.allValues) for (TinyAsk *x in t->questions.copy) if ([x.mark isEqual:tag]) { [x removeFromSuperview]; [t->questions removeObject:x]; questions = questions ?: [NSMutableArray new]; [questions addObject:x]; return x; } return nil; }
static BOOL oneDesk(void) { return !desks.count; }
static void everyDesk(void (NS_NOESCAPE ^f)(void)) { for (NSNumber *k in [@[@(deskNow)] arrayByAddingObjectsFromArray:desks.allKeys]) atDesk(k.integerValue, f); }
static NSInteger deskWith(NSWindow *w) {
    while (w.sheetParent) w = w.sheetParent; if (!w) return 0; if (w == window) return deskNow; for (NSNumber *k in desks) if (desks[k]->window == w) return k.integerValue;
    for (TinyApplet *a in applets.allValues) if (a.view.window == w) return deskNow; for (NSNumber *k in desks) for (TinyApplet *a in desks[k]->applets.allValues) if (a.view.window == w) return k.integerValue; return 0;
}
// The window that something belongs to: a page by who has it, as a film in full screen stands in a window of the Mac's own. 0 when it is none of these.
static NSInteger deskOf(id x) {
    if ([x isKindOfClass:WKScriptMessage.class]) x = ((WKScriptMessage *)x).webView; else if ([x isKindOfClass:WKDownload.class]) x = ((WKDownload *)x).webView; if ([x isKindOfClass:NSNotification.class]) x = ((NSNotification *)x).object;
    if ([x isKindOfClass:NSWindow.class]) return deskWith(x); if (![x isKindOfClass:WKWebView.class]) return 0; for (WKWebView *v in views.allValues) if (v == x) return deskNow; for (NSNumber *k in desks) for (WKWebView *v in desks[k]->views.allValues) if (v == x) return k.integerValue;
    // One in the menu bar that is closed has no window at all.
    for (TinyApplet *a in applets.allValues) if (a.view == x) return deskNow; for (NSNumber *k in desks) for (TinyApplet *a in desks[k]->applets.allValues) if (a.view == x) return k.integerValue; return deskWith(((NSView *)x).window);
}
// The window that has the page of a number. The interface has the same number in each, so that one is always the one at hand.
static NSInteger deskHaving(NSNumber *nr) { if (nr.integerValue <= FACE || views[nr]) return deskNow; for (NSNumber *k in desks) if (desks[k]->views[nr]) return k.integerValue; return deskNow; }
/// Blood turns to another window, and both sides always have the same one at hand.
void tiny_turn(int nr) { @autoreleasepool { turnTo(nr); } }
// What the Mac is about to tell a window, or a sheet of it, is for the one that it belongs to.
static void forEvent(NSEvent *e, void (NS_NOESCAPE ^f)(void)) {
    // For tests: all of it is laid away and taken up again each time, so that whatever would get lost on the way is missed at once.
    static int always = -1; if (always < 0) always = trying() && getenv("TINY_TURNS"); if (always) { NSInteger was = deskNow; turnTo(TRY); turnTo(was); }
    atDesk(deskWith(e.window) ?: deskFront, f);
}
@implementation NSEvent (Later)
+ (id)laterMonitor:(NSEventMask)m handler:(NSEvent *(^)(NSEvent *))f { return [self addLocalMonitorForEventsMatchingMask:m handler:^NSEvent *(NSEvent *e) { __block NSEvent *r = nil; forEvent(e, ^{ r = f(e); }); return r; }]; }
@end
#define addLocalMonitorForEventsMatchingMask laterMonitor
// The person turned to this window. What comes from outside, such as a link in a mail, goes to it.
static void deskSeen(void) { if (deskFront == deskNow) return; deskFront = deskNow; tell(@{ @"k": @"window" }); extSeen(); }
// A small app outside of all windows belongs to the one that opened it, whichever is at hand.
static NSInteger deskOutside(NSString *key) { if (applets[key]) return deskNow; for (NSNumber *k in desks) { TinyApplet *a = desks[k]->applets[key]; if (a && isOutside(a)) return k.integerValue; } return deskNow; }
// The clock of a feature rings in all windows, but it is heard only in the oldest: the others are silent for a while, or until somebody uses them. What plays goes on.
static void faceSound(BOOL on) { WKWebView *f = views[@FACE]; if (!f || !can(f, @"_mediaMutedState") || !can(f, @"_setPageMuted:")) return; SEL g = NSSelectorFromString(@"_mediaMutedState"), s = NSSelectorFromString(@"_setPageMuted:"); NSUInteger now = ((NSUInteger (*)(id, SEL))[f methodForSelector:g])(f, g); ((void (*)(id, SEL, NSUInteger))[f methodForSelector:s])(f, s, on ? now & ~(NSUInteger)1 : now | 1); }
static void unhush(void) { if (!hushed) return; hushed = NO; faceSound(YES); }
static void hush(void) { if (hushed || askYes(views[@FACE], @"_isPlayingAudio")) return; hushed = YES; faceSound(NO); dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 30 * NSEC_PER_SEC), dispatch_get_main_queue(), ^{ unhush(); }); }
// For tests: whether a window that was laid away leaves nothing behind, and has all of it again afterwards.
static void deskTold(void) {
    NSInteger at = deskNow, count = 0; BOOL same = YES; NSMutableArray *left = [NSMutableArray new];
#define X(n) __typeof__(n) was_##n = n; count++;
    OF_A_WINDOW
#undef X
    [desks removeObjectForKey:@(TRY)]; turnTo(TRY); static const char none[64];
#define X(n) if (memcmp(&n, none, sizeof n) && strcmp(#n, "appFront") && strcmp(#n, "appHere")) [left addObject:@#n];
    OF_A_WINDOW
#undef X
    turnTo(at);
#define X(n) if (memcmp(&n, &was_##n, sizeof n)) same = NO;
    OF_A_WINDOW
#undef X
    tell(@{ @"k": @"answer", @"tag": @"debug", @"v": json(@{ @"blank": left.count ? [left componentsJoinedByString:@" "] : @"nothing", @"same": @(same), @"count": @(count), @"now": @(deskNow) }) });
}
// Where a window stands is told a moment after it was moved, and again when it comes back after a start. In full screen it is where it goes afterwards.
static void frameSoon(void) {
    if (frameDue || !window) return; frameDue = YES; dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 350 * NSEC_PER_MSEC), dispatch_get_main_queue(), ^{ if (!frameDue || !window) return; frameDue = NO; BOOL full = (window.styleMask & NSWindowStyleMaskFullScreen) != 0; if (!full || !frameWas.size.width) frameWas = window.frame; NSRect f = frameWas;
        tell(@{ @"k": @"frame", @"at": @{ @"x": @(f.origin.x), @"y": @(f.origin.y), @"w": @(f.size.width), @"h": @(f.size.height), @"full": @(full), @"mini": @(window.miniaturized) } }); });
}
static void standAt(NSDictionary *d) {
    for (NSString *k in @[@"x", @"y"]) if (![d[k] isKindOfClass:NSNumber.class] || fabs([d[k] doubleValue]) > 1e5) return; double w = [d[@"w"] doubleValue], h = [d[@"h"] doubleValue]; NSRect f = window.frame; if (w >= 400 && h >= 300 && w < 2e4 && h < 2e4) f.size = NSMakeSize(w, h); else if ([d[@"top"] boolValue]) f.origin.y -= f.size.height; f.origin.x = [d[@"x"] doubleValue]; f.origin.y = [d[@"y"] doubleValue] - ([d[@"top"] boolValue] ? f.size.height : 0);
    // A screen that is gone takes no window with it.
    BOOL seen = NO; for (NSScreen *s in NSScreen.screens) { NSRect r = NSIntersectionRect(s.visibleFrame, f); if (r.size.width > 120 && r.size.height > 60) seen = YES; } if (!seen && !trying()) return; [window setFrame:f display:YES]; frameWas = f;
    if (!trying() && [d[@"full"] boolValue]) { NSWindow *me = window; dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 400 * NSEC_PER_MSEC), dispatch_get_main_queue(), ^{ if (!(me.styleMask & NSWindowStyleMaskFullScreen)) [me toggleFullScreen:nil]; }); } else if (!trying() && [d[@"mini"] boolValue]) [window miniaturize:nil];
}
static BOOL started; static NSInteger raised;
static void bringForward(void) { if (!started) raised = deskNow; if (!trying() && window.miniaturized) [window deminiaturize:nil]; [window makeKeyAndOrderFront:nil]; deskSeen(); if (trying()) [window orderBack:nil]; }
// Pages go to another window as they are: nothing is loaded anew, and what is typed in them stays.
static void handOver(NSArray *ids, NSInteger to) {
    TinyDesk *t = desks[@(to)]; if (!t) return; noOffer(); for (NSNumber *nr in ids) { if (![nr isKindOfClass:NSNumber.class] || nr.integerValue <= FACE || nr.integerValue >= TRY) continue; WKWebView *w = views[nr]; if (front == nr.integerValue) front = 0;
        NSMutableArray *l = [NSMutableArray new]; for (NSDictionary *b in besides) if (![b[@"id"] isEqual:nr]) [l addObject:b]; besides = l.count ? l : nil; if (!w) continue; NSView *f = frameOf(w); f.hidden = YES; NSUInteger was = extPlace(nr); [views removeObjectForKey:nr]; t->views[nr] = w; extMoved(nr, was); [t->window.contentView addSubview:f positioned:NSWindowBelow relativeTo:t->views[@FACE]]; } arrange();
}
// What is pulled goes along outside of its window as well, in front of all windows: its page as a small window, as that is what it would become. Over the
// tabs of another window, where it would go in, it is a card with its name.
static NSPanel *pullCard; static NSImage *pullPic; static NSInteger pullOf; static BOOL pullSmall;
static void pullTo(void) { if (!pullCard) return; NSPoint p = NSEvent.mouseLocation; BOOL big = pullPic && !pullSmall; [pullCard setFrameTopLeftPoint:big ? NSMakePoint(p.x - 130, p.y + 14) : NSMakePoint(p.x + 12, p.y - 10)]; }
// A window that a tab is held over for a moment comes to the front, so that where it would land is seen. One that is only passed stays where it is. From then on
// the two may lie over each other, and which one the mouse is on is told by what is on top: the page that it came from can't know.
static __weak NSWindow *pullOver, *pullFront; static NSTimer *pullWait; static const double PULL_REST = .35;
static void pullCovers(BOOL on) { inFace(on ? @"__covered(true)" : @"__covered(false)"); }
static void pullRests(NSWindow *on) {
    if (on == pullOver) return; pullOver = on; [pullWait invalidate]; pullWait = nil; if (!on || on == pullFront) return; NSInteger from = deskNow; __weak NSWindow *to = on;
    // Back over the one it came from: that is in front again at once, and knows by itself where the mouse is.
    if (on == window) { if (pullFront) { pullFront = nil; [on orderFront:nil]; pullCovers(NO); } return; }
    pullWait = [NSTimer timerWithTimeInterval:PULL_REST repeats:NO block:^(NSTimer *t) { pullWait = nil; if (!to || pullOver != to || !pullCard) return; pullFront = to; [to orderFront:nil]; atDesk(from, ^{ pullCovers(YES); }); }]; [NSRunLoop.mainRunLoop addTimer:pullWait forMode:NSRunLoopCommonModes];
}
static void pullGone(void) { [pullCard orderOut:nil]; pullCard = nil; pullPic = nil; pullOf = 0; [pullWait invalidate]; pullWait = nil; pullOver = pullFront = nil; }
// Given up, or back in its window: that one is in front as before.
static void pullBack(void) { BOOL was = pullFront != nil; pullGone(); if (was) { [window orderFront:nil]; pullCovers(NO); } }
static void pullDrawn(void) {
    NSView *v = pullCard.contentView; NSTextField *t = v.subviews.firstObject; NSImageView *i = v.subviews.lastObject; BOOL big = pullPic && !pullSmall; CGFloat w = big ? 260 : MIN(230, ceil(t.fittingSize.width)) + 28, h = big ? 196 : 34;
    if (i.hidden == big || pullCard.frame.size.width != w) { [pullCard setContentSize:NSMakeSize(w, h)]; v.layer.cornerRadius = big ? 12 : 9; t.frame = NSMakeRect(14, h - (big ? 23 : 26), w - 28, 18); i.hidden = !big; i.frame = NSMakeRect(0, 0, 260, 168); i.image = pullPic; [pullCard invalidateShadow]; } pullTo();
}
static void pullShown(NSString *says, NSInteger nr, BOOL small) {
    if (!says.length) return; pullSmall = small; if (pullCard) return pullDrawn(); NSTextField *t = [NSTextField labelWithString:says.length > 60 ? [[says substringToIndex:58] stringByAppendingString:@"…"] : says]; t.font = [NSFont systemFontOfSize:13]; t.lineBreakMode = NSLineBreakByTruncatingTail;
    pullCard = [[NSPanel alloc] initWithContentRect:NSMakeRect(0, 0, 60, 34) styleMask:NSWindowStyleMaskBorderless | NSWindowStyleMaskNonactivatingPanel backing:NSBackingStoreBuffered defer:NO]; pullCard.releasedWhenClosed = NO; pullCard.opaque = NO; pullCard.backgroundColor = NSColor.clearColor; pullCard.hasShadow = YES; pullCard.ignoresMouseEvents = YES; pullCard.level = NSFloatingWindowLevel; pullCard.appearance = window.appearance;
    NSVisualEffectView *v = [[NSVisualEffectView alloc] initWithFrame:NSMakeRect(0, 0, 60, 34)]; v.material = NSVisualEffectMaterialPopover; v.state = NSVisualEffectStateActive; v.wantsLayer = YES; v.layer.cornerCurve = kCACornerCurveContinuous; v.layer.masksToBounds = YES; NSImageView *i = [NSImageView new]; i.imageScaling = NSImageScaleAxesIndependently; i.hidden = YES; [v addSubview:t]; [v addSubview:i]; pullCard.contentView = v; pullDrawn(); [pullCard orderFront:nil];
    // The upper part of the page, as it looks now. One that sleeps has no picture and stays a card.
    WKWebView *w = views[@(nr)]; NSRect r = w.bounds; if (!w || r.size.width < 40 || r.size.height < 40) return; pullOf = nr; r.size.height = MIN(r.size.height, r.size.width * 168 / 260); if (!w.isFlipped) r.origin.y = w.bounds.size.height - r.size.height; WKSnapshotConfiguration *c = [WKSnapshotConfiguration new]; c.rect = r; c.snapshotWidth = @520;
    [w takeSnapshotWithConfiguration:c completionHandler:^(NSImage *p, NSError *e) { if (!p || !pullCard || pullOf != nr) return; pullPic = p; pullDrawn(); }];
}
// Over which window the mouse holds a tab, by the place that the interface it came from gives. The one on top counts.
static void whichWindow(NSDictionary *d) {
    NSView *in = window.contentView; double x = [d[@"x"] doubleValue], y = [d[@"y"] doubleValue]; NSPoint p = [window convertPointToScreen:NSMakePoint(x, in.bounds.size.height - y)]; NSWindow *on = nil; NSMutableArray *all = [NSApp.orderedWindows mutableCopy] ?: [NSMutableArray new]; for (TinyDesk *t in desks.allValues) if (![all containsObject:t->window]) [all addObject:t->window]; if (![all containsObject:window]) [all insertObject:window atIndex:0]; NSWindow *top = pullFront; if (top) { [all removeObject:top]; [all insertObject:top atIndex:0]; }
    for (NSWindow *w in all) { if (w.miniaturized || (!trying() && (!w.visible || !w.onActiveSpace)) || !NSPointInRect(p, w.frame)) continue; BOOL ours = w == window; for (TinyDesk *t in desks.allValues) if (t->window == w) ours = YES; if (ours) { on = w; break; } }
    // Over the tabs of another window it goes in among them, also anywhere in one that has none yet. Over its page it comes to stand beside that.
    NSPoint q = on ? [on convertPointFromScreen:p] : NSZeroPoint; double low = on.contentView.bounds.size.height - q.y; BOOL past = NO; if (on && on != window) { TinyDesk *t = desks[@(deskWith(on))]; NSArray *s = t->placed[@"side"]; BOOL some = NO; for (NSNumber *k in t->views) if (k.integerValue > FACE && k.integerValue < TRY) some = YES; past = some && s.count == 4 && !NSPointInRect(NSMakePoint(q.x, low), NSInsetRect(NSMakeRect([s[0] doubleValue], [s[1] doubleValue], [s[2] doubleValue], [s[3] doubleValue]), -6, -6)); }
    NSArray *ids = [d[@"ids"] isKindOfClass:NSArray.class] ? d[@"ids"] : @[]; if ([d[@"end"] boolValue]) pullGone(); else { pullRests(on); } if (![d[@"end"] boolValue]) pullShown(words(d[@"says"]), [ids.firstObject integerValue], on && on != window && !past);
    BOOL far = !NSPointInRect(p, NSInsetRect(window.frame, -24, -24)); tell(@{ @"k": @"carried", @"to": @(on ? deskWith(on) : 0), @"x": @(q.x), @"y": @(low), @"end": @([d[@"end"] boolValue]), @"far": @(far), @"page": @(past), @"group": @([d[@"group"] boolValue]), @"ids": ids, @"nr": d[@"nr"] ?: @0, @"at": @{ @"x": @(p.x - 110), @"y": @(p.y + 60), @"top": @YES } });
}
// With a window that was in front gone, the Mac doesn't always give the keyboard to the next one. That looks alive, and keys of the menus work in it, but there is no
// cursor in its fields, and what is typed goes nowhere. So the one on top gets it. Not while another app is in front, and never away from one that has it.
static void keysGoOn(void) {
    if (!NSApp.active || (NSApp.keyWindow && NSApp.keyWindow.visible)) return; NSWindow *next = nil; NSMutableArray *own = [NSMutableArray arrayWithObject:window]; for (TinyDesk *t in desks.allValues) if (t->window) [own addObject:t->window];
    for (NSWindow *w in NSApp.orderedWindows) if ([own containsObject:w] && !w.miniaturized && (trying() || (w.visible && w.onActiveSpace))) { next = w; break; } if (!next && trying()) next = window; [(next.attachedSheet ?: next) makeKeyWindow];
}
// The same for whatever else closes: a small app that goes back into the browser, the list of passwords, a page that opened in a window of its own.
__attribute__((constructor)) static void keysAfter(void) { @autoreleasepool { [NSNotificationCenter.defaultCenter addObserverForName:NSWindowWillCloseNotification object:nil queue:nil usingBlock:^(NSNotification *n) { dispatch_async(dispatch_get_main_queue(), ^{ if (window) atDesk(deskFront, ^{ keysGoOn(); }); }); }]; } }
// Closes the window at hand for good. What goes on beyond it moves to another one: tests of the chat, questions that wait, and small apps with windows of their own.
static void shutWindow(NSInteger to) {
    TinyDesk *t = desks[@(to)]; if (!t) return; NSWindow *w = window;
    for (NSNumber *k in views.allKeys) if (k.integerValue >= TRY) { WKWebView *v = views[k]; [views removeObjectForKey:k]; [t->window.contentView addSubview:v]; t->views[k] = v; }
    if (questions.count) { t->questions = t->questions ?: [NSMutableArray new]; for (TinyAsk *q in questions) { [q removeFromSuperview]; q.hidden = YES; [t->questions addObject:q]; } }
    for (NSString *k in applets.allKeys) { TinyApplet *a = applets[k]; if (isOutside(a) && !t->applets[k]) { t->applets = t->applets ?: [NSMutableDictionary new]; t->applets[k] = a; } else [a close]; }
    // Nobody has to look for a question that came from the other window.
    NSArray *asks_ = questions.copy; atDesk(to, ^{ for (TinyAsk *q in asks_) showToast(q); });
    if (floating && views[@(floating)]) videoBack(); for (TinyNote *n in notes) { [n.clock invalidate]; n.clock = nil; } noOffer(); for (NSNumber *k in views.allKeys) letGo(k);
    extWindow(NO); w.delegate = nil; if (w.frameAutosaveName.length) { NSRect f = t->window.frame; [w setFrameAutosaveName:@""]; [t->window setFrameAutosaveName:@"theseus"]; if (!NSEqualRects(f, t->window.frame)) [t->window setFrame:f display:YES]; } [w close]; changeWith([TinyDesk new]); if (deskFront == deskNow) atDesk(to, ^{ deskSeen(); });
    // At once, and by keysAfter again once the Mac is through with it.
    atDesk(to, ^{ keysGoOn(); });
}
// For tests: all windows, from the first number on.
static void desksTold(void) {
    NSMutableArray *a = [NSMutableArray new]; everyDesk(^{ NSMutableArray *p = [NSMutableArray new]; for (NSNumber *k in views) if (k.integerValue > FACE && k.integerValue < TRY && frameOf(views[k]).window == window) [p addObject:k]; [a addObject:@{ @"id": @(deskNow), @"x": @(window.frame.origin.x), @"y": @(window.frame.origin.y), @"w": @(window.frame.size.width), @"h": @(window.frame.size.height), @"title": window.title, @"pages": p, @"notes": @(notes.count), @"key": @(window.isKeyWindow) }]; });
    [a sortUsingDescriptors:@[[NSSortDescriptor sortDescriptorWithKey:@"id" ascending:YES]]]; tell(@{ @"k": @"answer", @"tag": @"debug", @"v": json(@{ @"windows": a, @"front": @(deskFront) }) });
}
