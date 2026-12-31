// What a page asks for over the network, as the developer tools show it, for when the person asks the chat why something doesn't work. WebKit tells the browser
// itself, so the page is not touched and can't notice. Kept in memory only, for the page that is there now, and never for private tabs. No headers, no bodies.
static NSMutableDictionary<NSNumber *, NSMutableArray<NSMutableDictionary *> *> *requests_;
static const NSUInteger ASKED_MOST = 400;
static NSMutableDictionary *askedOne(NSNumber *nr, id load) { NSNumber *n = [load valueForKey:@"resourceLoadID"]; for (NSMutableDictionary *d in requests_[nr].reverseObjectEnumerator) if ([d[@"n"] isEqual:n]) return d; return nil; }
static double nowMs(void) { static double from; double t = NSProcessInfo.processInfo.systemUptime; if (!from) from = t - 1; return round((t - from) * 1000); }
static NSString *shortUrl(NSURL *u) { NSString *s = u.absoluteString ?: @""; return s.length > 700 ? [s substringToIndex:700] : s; }
@interface TinyWeb (Devtools) @end
@implementation TinyWeb (Devtools)
- (void)webView:(WKWebView *)w resourceLoad:(id)l didSendRequest:(NSURLRequest *)r { NSNumber *nr = number(w); if (nr.integerValue <= FACE || nr.integerValue >= TRY || ![r.URL.scheme hasPrefix:@"http"]) return; NSNumber *type = [l valueForKey:@"resourceType"]; requests_ = requests_ ?: [NSMutableDictionary new];
    if (type.integerValue == 3 && ![l valueForKey:@"parentFrame"]) requests_[nr] = [NSMutableArray new]; NSMutableArray *a = requests_[nr] ?: (requests_[nr] = [NSMutableArray new]); if (a.count >= ASKED_MOST) [a removeObjectAtIndex:MIN(1, a.count - 1)]; [a addObject:[@{ @"n": [l valueForKey:@"resourceLoadID"], @"u": shortUrl(r.URL), @"m": r.HTTPMethod ?: @"GET", @"k": type ?: @0, @"t": @(nowMs()) } mutableCopy]]; }
- (void)webView:(WKWebView *)w resourceLoad:(id)l didReceiveResponse:(NSURLResponse *)r { NSMutableDictionary *d = askedOne(number(w), l); if (!d) return; if ([r isKindOfClass:NSHTTPURLResponse.class]) d[@"s"] = @(((NSHTTPURLResponse *)r).statusCode); d[@"g"] = @(nowMs()); }
- (void)webView:(WKWebView *)w resourceLoad:(id)l didCompleteWithError:(NSError *)e response:(NSURLResponse *)r { NSMutableDictionary *d = askedOne(number(w), l); if (!d) return; d[@"e"] = @(nowMs()); if (e) d[@"x"] = e.code == NSURLErrorCancelled ? @"cancelled" : e.localizedDescription ?: @"failed"; }
@end
static void listenTo(WKWebView *w) { if (can(w, @"_setResourceLoadDelegate:")) ((void (*)(id, SEL, id))[w methodForSelector:NSSelectorFromString(@"_setResourceLoadDelegate:")])(w, NSSelectorFromString(@"_setResourceLoadDelegate:"), web); }
// One that a blocker stopped. WebKit tells of these on another way.
static void askedStopped(NSNumber *nr, NSURL *u) { NSMutableArray *a = requests_[nr]; if (!a || a.count >= ASKED_MOST) return; double t = nowMs(); [a addObject:[@{ @"u": shortUrl(u), @"m": @"", @"k": @0, @"t": @(t), @"e": @(t), @"b": @1 } mutableCopy]]; }
// Mistakes of a page that nobody caught, and things that didn't load, from its first moment on. In a world of our own, where the page can't see it.
static NSString *const WRONGS = @"(()=>{const l=globalThis.__wrongs=[],add=(k,v)=>{if(l.length<120)l.push([k,String(v).slice(0,400),Math.round(performance.now())])};addEventListener('error',e=>{const t=e.target;t&&t!==window&&t.localName?add('load',t.localName+' '+(t.src||t.href||'')):add('error',(e.message||'error')+(e.filename?' at '+e.filename+':'+e.lineno:''))},true);addEventListener('unhandledrejection',e=>{let r='';try{r=e.reason?.stack?.split('\\n')[0]&&e.reason?.message||String(e.reason)}catch{}add('promise',r||'a promise failed')});addEventListener('securitypolicyviolation',e=>add('policy',e.violatedDirective+' stopped '+e.blockedURI))})()";
// What the page writes to its console, from the moment that somebody asks. Before that its console is left alone, as pages can tell.
static NSString *const HEARS = @"const k=Symbol.for('theseus.console');if(!globalThis[k]){const l=[];Object.defineProperty(globalThis,k,{value:l});for(const n of ['error','warn','log','info','debug']){const was=console[n];console[n]=function(...a){try{if(l.length>=300)l.shift();l.push([n,a.map(x=>{try{return typeof x==='string'?x:x instanceof Error?x.stack?.split('\\n').slice(0,2).join(' ')||String(x):JSON.stringify(x)??String(x)}catch{return String(x)}}).join(' ').slice(0,400),Math.round(performance.now())])}catch{}return was.apply(this,a)}}return JSON.stringify({since:Math.round(performance.now()),new:true,l:[]})}return JSON.stringify({l:globalThis[k]})";
static NSMutableSet<NSNumber *> *hearing;
static void devLook(NSNumber *nr, NSString *tag, NSString *look, BOOL again) {
    WKWebView *w = views[nr]; void (^no)(void) = ^{ tell(@{ @"k": @"answer", @"tag": tag, @"bad": @YES, @"v": @"" }); }; if (!w || nr.integerValue <= FACE || nr.integerValue >= TRY) return no();
    void (^take)(void) = ^{ __block BOOL done = NO; NSMutableDictionary *all = [@{ @"url": w.URL.absoluteString ?: @"", @"loading": @(w.loading), @"now": @(nowMs()), @"asked": [requests_[nr] copy] ?: @[] } mutableCopy]; void (^send)(void) = ^{ if (done) return; done = YES; tell(@{ @"k": @"answer", @"tag": tag, @"bad": @NO, @"v": json(all) }); };
        [w callAsyncJavaScript:HEARS arguments:nil inFrame:nil inContentWorld:WKContentWorld.pageWorld completionHandler:^(id r, NSError *e) { if (words(r).length < 200000) all[@"console"] = words(r); [w callAsyncJavaScript:look arguments:nil inFrame:nil inContentWorld:ours completionHandler:^(id r, NSError *e) { all[@"page"] = words(r); send(); }]; }];
        // A page that hangs doesn't answer. That is worth knowing, and what it asked for is known all the same.
        dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 5 * NSEC_PER_SEC), dispatch_get_main_queue(), ^{ if (!done) { all[@"hangs"] = @YES; send(); } }); };
    if (!again) return take(); hearing = hearing ?: [NSMutableSet new]; [hearing addObject:nr]; [w reload]; dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 6 * NSEC_PER_SEC), dispatch_get_main_queue(), ^{ [hearing removeObject:nr]; take(); });
}
// Loaded anew to be listened to: its console is heard as soon as the new page begins.
static void devBegan(NSNumber *nr, WKWebView *w) { if ([hearing containsObject:nr]) [w callAsyncJavaScript:HEARS arguments:nil inFrame:nil inContentWorld:WKContentWorld.pageWorld completionHandler:nil]; }
static void askedGone(NSNumber *nr) { [requests_ removeObjectForKey:nr]; [hearing removeObject:nr]; }
