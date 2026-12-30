// Copies that run for tests are never seen. A window used to stand in front for a moment until it was sent to the back, and with many tests in a
// row nobody could work on the Mac meanwhile. So from before the first window is made, all windows of such a copy, sheets and panels too, are
// see-through for good and let the mouse pass, and the copy has no place in the Dock and can't come to the front.
// TINY_SHOW=1 lets one be seen, for the few things that need eyes or a real mouse.
#import <objc/runtime.h>
static id (*windowMade)(id, SEL, NSRect, NSWindowStyleMask, NSBackingStoreType, BOOL); static void (*alphaSet)(id, SEL, CGFloat); static BOOL (*policySet)(id, SEL, NSApplicationActivationPolicy);
static void neverSeen(NSWindow *w) { alphaSet(w, @selector(setAlphaValue:), 0); w.ignoresMouseEvents = YES; w.hasShadow = NO; w.animationBehavior = NSWindowAnimationBehaviorNone; w.collectionBehavior |= NSWindowCollectionBehaviorIgnoresCycle; }
static id quietWindow(id me, SEL s, NSRect r, NSWindowStyleMask m, NSBackingStoreType b, BOOL d) { id w = windowMade(me, s, r, m, b, d); if (w) neverSeen(w); return w; }
static void quietAlpha(id me, SEL s, CGFloat a) { alphaSet(me, s, 0); }
// The Mac brings an app that starts to the front by itself, whatever the app says. Only one that is prohibited to be there is left where it is.
static BOOL quietPolicy(id me, SEL s, NSApplicationActivationPolicy p) { policySet(me, s, NSApplicationActivationPolicyProhibited); return YES; }
static void notNow(id me, SEL s) {} static void notNowEither(id me, SEL s, BOOL b) {} static NSInteger noCall(id me, SEL s, NSRequestUserAttentionType t) { return 0; }
// Hidden windows never have the keyboard, and pages in them hear little of the mouse. With TINY_KEY=1 one of them at a time acts as if it had it,
// as the window somebody works in does. Nothing of that is seen or heard outside of the copy.
static __weak NSWindow *actsKey; static BOOL isKeyNow(NSWindow *me, SEL s) { return me == actsKey; }
static void beKey(NSWindow *me, SEL s) { NSWindow *was = actsKey; if (was == me || !me.canBecomeKeyWindow) return; actsKey = me; NSNotificationCenter *c = NSNotificationCenter.defaultCenter; if (was) [c postNotificationName:NSWindowDidResignKeyNotification object:was]; [c postNotificationName:NSWindowDidBecomeKeyNotification object:me]; }
static void (*frontWas)(id, SEL, id); static void beKeyInFront(NSWindow *me, SEL s, id x) { frontWas(me, s, x); beKey(me, s); }
static BOOL alwaysIs(id me, SEL s) { return YES; } static NSWindow *keyOne(id me, SEL s) { return actsKey; }
static void *instead(Class c, SEL s, void *with) { Method m = class_getInstanceMethod(c, s); return m ? (void *)method_setImplementation(m, (IMP)with) : NULL; }
__attribute__((constructor)) static void quietTests(void) {
    @autoreleasepool {
        if (!getenv("TINY_TEST") || getenv("TINY_SHOW") || [NSBundle.mainBundle.bundlePath hasSuffix:@".app"]) return;
        alphaSet = instead(NSWindow.class, @selector(setAlphaValue:), quietAlpha); windowMade = instead(NSWindow.class, @selector(initWithContentRect:styleMask:backing:defer:), quietWindow); policySet = instead(NSApplication.class, @selector(setActivationPolicy:), quietPolicy);
        if (getenv("TINY_KEY")) { instead(NSWindow.class, @selector(isKeyWindow), isKeyNow); instead(NSWindow.class, @selector(makeKeyWindow), beKey); frontWas = instead(NSWindow.class, @selector(makeKeyAndOrderFront:), beKeyInFront); instead(NSApplication.class, @selector(keyWindow), keyOne); instead(NSApplication.class, @selector(isActive), alwaysIs); [NSNotificationCenter.defaultCenter addObserverForName:NSWindowWillCloseNotification object:nil queue:nil usingBlock:^(NSNotification *n) { if (n.object != actsKey) return; for (NSWindow *w in NSApp.windows) if (w != actsKey && w.canBecomeMainWindow && w.contentView.frame.size.width > 300) { beKey(w, NULL); break; } }]; }
        instead(NSApplication.class, @selector(activateIgnoringOtherApps:), notNowEither); instead(NSApplication.class, NSSelectorFromString(@"activate"), notNow); instead(NSApplication.class, @selector(requestUserAttention:), noCall); instead(NSRunningApplication.class, @selector(activateWithOptions:), noCall);
    }
}
