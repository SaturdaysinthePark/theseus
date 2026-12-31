// What answers later: a page, a sheet, a clock, a server, a program. By then another window may be at hand. So each of these is asked through here:
// the window that asks is remembered, and it is turned to again before the answer comes in. The names of the Mac stay in use everywhere; the lines at the
// end lead them here. Everything of the Mac has to be included before that, so it stands here and not where it is used.
#include <Carbon/Carbon.h>
#include <CommonCrypto/CommonDigest.h>
#import <CommonCrypto/CommonCryptor.h>
#import <CommonCrypto/CommonKeyDerivation.h>
#import <Security/Security.h>
#import <Vision/Vision.h>
#import <sqlite3.h>
#import <QuartzCore/QuartzCore.h>

// Which window is at hand (desks.h), and which one the person was in last.
static NSInteger deskNow = 1, deskFront = 1; static void turnTo(NSInteger nr); static BOOL deskThere(NSInteger nr);
// Beside the main thread nothing is turned to. What runs there only hands on for which window it does.
static __thread NSInteger deskAside; static NSInteger deskHere(void) { return NSThread.isMainThread ? deskNow : deskAside; }
// Does something in a window, and then goes back to the one at hand. If that window was closed meanwhile, it is done in the one at hand.
static void atDesk(NSInteger nr, void (NS_NOESCAPE ^f)(void)) {
    if (!NSThread.isMainThread) { NSInteger was = deskAside; deskAside = nr; f(); deskAside = was; return; }
    if (nr == deskNow || !deskThere(nr)) return f(); NSInteger was = deskNow; turnTo(nr); @try { f(); } @finally { turnTo(was); }
}
static dispatch_block_t here0(dispatch_block_t f) { if (!f) return nil; NSInteger n = deskHere(); return ^{ atDesk(n, f); }; }
static void (^here1(void (^f)(id)))(id) { if (!f) return nil; NSInteger n = deskHere(); return ^(id a) { atDesk(n, ^{ f(a); }); }; }
static void (^here2(void (^f)(id, id)))(id, id) { if (!f) return nil; NSInteger n = deskHere(); return ^(id a, id b) { atDesk(n, ^{ f(a, b); }); }; }
static void (^here3(void (^f)(id, id, id)))(id, id, id) { if (!f) return nil; NSInteger n = deskHere(); return ^(id a, id b, id c) { atDesk(n, ^{ f(a, b, c); }); }; }
static void (^hereN(void (^f)(NSInteger)))(NSInteger) { if (!f) return nil; NSInteger n = deskHere(); return ^(NSInteger a) { atDesk(n, ^{ f(a); }); }; }

@implementation WKWebView (Later)
- (void)laterEvaluate:(NSString *)s completionHandler:(void (^)(id, NSError *))f { [self evaluateJavaScript:s completionHandler:here2(f)]; }
- (void)laterEvaluate:(NSString *)s inFrame:(WKFrameInfo *)i inContentWorld:(WKContentWorld *)w completionHandler:(void (^)(id, NSError *))f { [self evaluateJavaScript:s inFrame:i inContentWorld:w completionHandler:here2(f)]; }
- (void)laterCall:(NSString *)s arguments:(NSDictionary *)a inFrame:(WKFrameInfo *)i inContentWorld:(WKContentWorld *)w completionHandler:(void (^)(id, NSError *))f { [self callAsyncJavaScript:s arguments:a inFrame:i inContentWorld:w completionHandler:here2(f)]; }
- (void)laterPicture:(WKSnapshotConfiguration *)c completionHandler:(void (^)(NSImage *, NSError *))f { [self takeSnapshotWithConfiguration:c completionHandler:here2(f)]; }
- (void)laterPaper:(WKPDFConfiguration *)c completionHandler:(void (^)(NSData *, NSError *))f { [self createPDFWithConfiguration:c completionHandler:here2(f)]; }
- (void)laterFind:(NSString *)s withConfiguration:(WKFindConfiguration *)c completionHandler:(void (^)(WKFindResult *))f { [self findString:s withConfiguration:c completionHandler:here1(f)]; }
@end
@implementation NSAlert (Later)
- (void)laterSheet:(NSWindow *)w completionHandler:(void (^)(NSModalResponse))f { [self beginSheetModalForWindow:w completionHandler:hereN(f)]; }
@end
@implementation NSSavePanel (Later)
- (void)laterSheet:(NSWindow *)w completionHandler:(void (^)(NSModalResponse))f { [self beginSheetModalForWindow:w completionHandler:hereN(f)]; }
@end
@implementation NSURLSession (Later)
- (NSURLSessionDataTask *)laterAsk:(NSURLRequest *)q { return [self dataTaskWithRequest:q]; }
- (NSURLSessionDataTask *)laterAsk:(NSURLRequest *)q completionHandler:(void (^)(NSData *, NSURLResponse *, NSError *))f { return [self dataTaskWithRequest:q completionHandler:here3(f)]; }
- (NSURLSessionDataTask *)laterGet:(NSURL *)u completionHandler:(void (^)(NSData *, NSURLResponse *, NSError *))f { return [self dataTaskWithURL:u completionHandler:here3(f)]; }
- (NSURLSessionDownloadTask *)laterFetch:(NSURL *)u completionHandler:(void (^)(NSURL *, NSURLResponse *, NSError *))f { return [self downloadTaskWithURL:u completionHandler:here3(f)]; }
@end
@implementation NSTimer (Later)
+ (NSTimer *)laterClock:(NSTimeInterval)t repeats:(BOOL)r block:(void (^)(NSTimer *))f { return [self scheduledTimerWithTimeInterval:t repeats:r block:here1(f)]; }
+ (NSTimer *)laterClockFor:(NSTimeInterval)t repeats:(BOOL)r block:(void (^)(NSTimer *))f { return [self timerWithTimeInterval:t repeats:r block:here1(f)]; }
@end
@implementation NSAnimationContext (Later)
+ (void)laterMove:(void (NS_NOESCAPE ^)(NSAnimationContext *))m completionHandler:(void (^)(void))f { [self runAnimationGroup:m completionHandler:here0(f)]; }
@end
@implementation NSTask (Later)
- (void (^)(NSTask *))laterEnds { return self.terminationHandler; }
- (void)setLaterEnds:(void (^)(NSTask *))f { self.terminationHandler = here1(f); }
@end
@implementation NSFileHandle (Later)
- (void (^)(NSFileHandle *))laterReads { return self.readabilityHandler; }
- (void)setLaterReads:(void (^)(NSFileHandle *))f { self.readabilityHandler = here1(f); }
@end
@implementation WKHTTPCookieStore (Later)
- (void)laterCookies:(void (^)(NSArray<NSHTTPCookie *> *))f { [self getAllCookies:here1(f)]; }
@end
@implementation NSWorkspace (Later)
- (void)laterApp:(NSURL *)u configuration:(NSWorkspaceOpenConfiguration *)c completionHandler:(void (^)(NSRunningApplication *, NSError *))f { [self openApplicationAtURL:u configuration:c completionHandler:here2(f)]; }
@end
@implementation QLThumbnailGenerator (Later)
- (void)laterThumb:(QLThumbnailGenerationRequest *)r completionHandler:(void (^)(QLThumbnailRepresentation *, NSError *))f { [self generateBestRepresentationForRequest:r completionHandler:here2(f)]; }
@end
@implementation LAContext (Later)
- (void)laterPolicy:(LAPolicy)p localizedReason:(NSString *)s reply:(void (^)(BOOL, NSError *))f { NSInteger n = deskHere(); [self evaluatePolicy:p localizedReason:s reply:^(BOOL ok, NSError *e) { atDesk(n, ^{ f(ok, e); }); }]; }
@end
// The stores of sites and of extensions clear in the same words.
@implementation NSObject (Later)
- (void)laterRecords:(NSSet *)t completionHandler:(void (^)(NSArray *))f { [(WKWebsiteDataStore *)self fetchDataRecordsOfTypes:t completionHandler:here1(f)]; }
- (void)laterClear:(NSSet *)t forDataRecords:(NSArray *)r completionHandler:(void (^)(void))f { [(WKWebsiteDataStore *)self removeDataOfTypes:t forDataRecords:r completionHandler:here0(f)]; }
- (void)laterClear:(NSSet *)t modifiedSince:(NSDate *)d completionHandler:(void (^)(void))f { [(WKWebsiteDataStore *)self removeDataOfTypes:t modifiedSince:d completionHandler:here0(f)]; }
- (void)laterClear:(NSSet *)t fromDataRecords:(NSArray *)r completionHandler:(void (^)(void))f { if (@available(macOS 15.4, *)) [(WKWebExtensionController *)self removeDataOfTypes:t fromDataRecords:r completionHandler:here0(f)]; }
@end
@implementation NSWorkspace (LaterFiles)
- (void)laterFiles:(NSArray<NSURL *> *)u withApplicationAtURL:(NSURL *)a configuration:(NSWorkspaceOpenConfiguration *)c completionHandler:(void (^)(NSRunningApplication *, NSError *))f { [self openURLs:u withApplicationAtURL:a configuration:c completionHandler:here2(f)]; }
@end
#define fetchDataRecordsOfTypes laterRecords
#define removeDataOfTypes laterClear
#define openURLs laterFiles
#define evaluateJavaScript laterEvaluate
#define callAsyncJavaScript laterCall
#define takeSnapshotWithConfiguration laterPicture
#define createPDFWithConfiguration laterPaper
#define findString laterFind
#define beginSheetModalForWindow laterSheet
#define dataTaskWithRequest laterAsk
#define dataTaskWithURL laterGet
#define downloadTaskWithURL laterFetch
#define scheduledTimerWithTimeInterval laterClock
#define timerWithTimeInterval laterClockFor
#define runAnimationGroup laterMove
#define terminationHandler laterEnds
#define readabilityHandler laterReads
#define getAllCookies laterCookies
#define openApplicationAtURL laterApp
#define generateBestRepresentationForRequest laterThumb
#define evaluatePolicy laterPolicy
#define dispatch_after(t, q, ...) dispatch_after(t, q, here0(__VA_ARGS__))
#define dispatch_async(q, ...) dispatch_async(q, here0(__VA_ARGS__))
#define dispatch_group_notify(g, q, ...) dispatch_group_notify(g, q, here0(__VA_ARGS__))

// What WebKit says of a page is for the window that the page stands in. So whoever listens to it stands behind a door that turns to that one first.
// With a single window the door is open, and nothing goes another way than before.
static NSInteger deskOf(id x); static BOOL oneDesk(void);
@interface TinyDoor : NSProxy { @public __weak id to; } @end
@implementation TinyDoor
- (id)forwardingTargetForSelector:(SEL)s { return oneDesk() ? to : nil; }
- (BOOL)respondsToSelector:(SEL)s { return [to respondsToSelector:s]; }
- (BOOL)conformsToProtocol:(Protocol *)p { return [to conformsToProtocol:p]; }
- (NSMethodSignature *)methodSignatureForSelector:(SEL)s { return [to methodSignatureForSelector:s] ?: [NSMethodSignature signatureWithObjCTypes:"v@:"]; }
- (void)forwardInvocation:(NSInvocation *)i {
    id me = to; if (!me) return; NSInteger nr = 0; NSMethodSignature *m = i.methodSignature; for (NSUInteger k = 2; k < m.numberOfArguments && !nr; k++) { const char *t = [m getArgumentTypeAtIndex:k]; if (t[0] != '@' || t[1] == '?') continue; __unsafe_unretained id x = nil; [i getArgument:&x atIndex:k]; nr = deskOf(x); }
    atDesk(nr ?: deskNow, ^{ [i invokeWithTarget:me]; });
}
@end
static id doorTo(id to) { TinyDoor *d = [TinyDoor alloc]; d->to = to; return d; }
static id doorOn(id view, id to) { static char key; id d = doorTo(to); objc_setAssociatedObject(view, &key, d, OBJC_ASSOCIATION_RETAIN); return d; }
static void everyDesk(void (NS_NOESCAPE ^f)(void));
static NSInteger deskHaving(NSNumber *nr); static WKWebView *anyView(NSNumber *nr); static NSArray<NSNumber *> *deskNumbers(void); static BOOL deskSecret(NSInteger nr); static void bringForward(void);
