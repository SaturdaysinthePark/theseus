// Blood's window toolkit keeps three pictures of the whole window to draw on: 56 MB on a Retina screen, and more in a bigger window. Nothing of
// Theseus is drawn there, as the web view covers all of it. So that layer is held at a few pixels. The toolkit asks for the full size again
// whenever the window changes, and gets the few pixels then too.
#import <QuartzCore/QuartzCore.h>
static CAMetalLayer *drawnOn(CALayer *l) { if ([l isKindOfClass:CAMetalLayer.class]) return (id)l; for (CALayer *s in l.sublayers) { CAMetalLayer *m = drawnOn(s); if (m) return m; } return nil; }
static void stayFew(id me, SEL s, CGSize z) { struct objc_super up = { me, class_getSuperclass(object_getClass(me)) }; ((void (*)(struct objc_super *, SEL, CGSize))objc_msgSendSuper)(&up, s, CGSizeMake(16, 16)); }
static void slim(NSWindow *w) {
    CAMetalLayer *m = drawnOn(w.contentView.layer); if (!m) return;
    Class was = object_getClass(m), few = objc_allocateClassPair(was, "TinySlimLayer", 0); if (!few) return;
    class_addMethod(few, @selector(setDrawableSize:), (IMP)stayFew, method_getTypeEncoding(class_getInstanceMethod(was, @selector(setDrawableSize:)))); objc_registerClassPair(few);
    object_setClass(m, few); m.drawableSize = CGSizeZero; m.contents = nil;
}
