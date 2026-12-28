// What the page in front says, handed on once somebody has been on it for a moment. Never from private tabs, nor from a page that
// asks for a password or a card. Whether it is kept is decided in kept.blood. Also: what tabs cost, and what to do when memory is short.
#import <libproc.h>
#import <mach/mach_time.h>
static BOOL remembers = YES; static NSInteger readTurn;
static void readSoon(void) {
    if (!remembers) return; NSInteger mine = ++readTurn, nr = front; WKWebView *w = views[@(nr)]; if (!w || nr <= FACE || nr >= TRY || (hidden && w.configuration.websiteDataStore == hidden)) return; NSURL *u = w.URL;
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (trying() ? 700 : 4000) * NSEC_PER_MSEC), dispatch_get_main_queue(), ^{
        if (mine != readTurn || front != nr || views[@(nr)] != w || !remembers) return; if (w.loading) return readSoon(); if (![w.URL isEqual:u]) return readSoon(); if (![@[@"http", @"https"] containsObject:u.scheme.lowercaseString ?: @""]) return;
        [w callAsyncJavaScript:@"const q='input[type=password],input[autocomplete^=cc-],input[autocomplete*=\" cc-\"],input[autocomplete=one-time-code],input[name*=cardnumber i],input[name*=cvv i],input[name*=cvc i]';if([...document.querySelectorAll(q)].some(e=>e.checkVisibility?.()??true))return '';const m=document.querySelector('main,article,[role=main]'),t=(m?.innerText??'').length>600?m.innerText:document.body?.innerText??'';return t.slice(0,60000).replace(/\\0/g,' ')" arguments:nil inFrame:nil inContentWorld:ours completionHandler:^(id r, NSError *e) { if (words(r).length && front == nr && [w.URL isEqual:u]) tell(@{ @"k": @"read", @"id": @(nr), @"url": u.absoluteString, @"title": w.title ?: @"", @"v": r }); }]; });
}
static struct rusage_info_v4 used_(pid_t p) { struct rusage_info_v4 r = { 0 }; if (p > 0) proc_pid_rusage(p, RUSAGE_INFO_V4, (rusage_info_t *)&r); return r; }
static pid_t pidOf(WKWebView *w) { SEL s = NSSelectorFromString(@"_webProcessIdentifier"); return can(w, @"_webProcessIdentifier") ? ((pid_t (*)(id, SEL))[w methodForSelector:s])(w, s) : 0; }
// Memory and work of each open tab, over half a second. Tabs of one site can share a process, and then its cost.
static void costs(NSString *tag) {
    NSMutableDictionary *was = [NSMutableDictionary new]; for (NSNumber *k in views) if (k.integerValue > FACE && k.integerValue < TRY) { struct rusage_info_v4 r = used_(pidOf(views[k])); was[k] = @(r.ri_user_time + r.ri_system_time); } NSTimeInterval t = NSProcessInfo.processInfo.systemUptime;
    static mach_timebase_info_data_t base; if (!base.denom) mach_timebase_info(&base);
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 500 * NSEC_PER_MSEC), dispatch_get_main_queue(), ^{ NSTimeInterval dt = NSProcessInfo.processInfo.systemUptime - t; NSMutableArray *a = [NSMutableArray new]; NSCountedSet *shared = [NSCountedSet new]; dispatch_group_t g = dispatch_group_create(); for (NSNumber *k in was) if (views[k]) [shared addObject:@(pidOf(views[k]))];
        for (NSNumber *k in was) { WKWebView *w = views[k]; if (!w) continue; pid_t p = pidOf(w); struct rusage_info_v4 r = used_(p); double ns = (double)(r.ri_user_time + r.ri_system_time - [was[k] unsignedLongLongValue]) * base.numer / base.denom; NSMutableDictionary *d = [@{ @"id": k, @"mb": @(round(r.ri_phys_footprint / 1048576.0)), @"cpu": @(MAX(0, round(ns / 1e7 / dt))), @"with": @([shared countForObject:@(p)]), @"pid": @(p), @"busy": @(inUse(w, k)) } mutableCopy]; [a addObject:d];
            dispatch_group_enter(g); __block BOOL left = NO; void (^leave)(void) = ^{ if (!left) { left = YES; dispatch_group_leave(g); } }; [w callAsyncJavaScript:@"return !!globalThis.__unsent?.()" arguments:nil inFrame:nil inContentWorld:ours completionHandler:^(id v, NSError *e) { d[@"unsent"] = @([v isKindOfClass:NSNumber.class] && [v boolValue]); leave(); }]; dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 600 * NSEC_PER_MSEC), dispatch_get_main_queue(), leave); }
        dispatch_group_notify(g, dispatch_get_main_queue(), ^{ inFace([NSString stringWithFormat:@"__costs(%@)", json(a)]); }); });
}
// The Mac says when memory runs short. Then the tabs that waited longest go to sleep, before everything becomes slow.
static void shortOf(BOOL much) { tell(@{ @"k": @"tight", @"much": @(much) }); }
static void feelPressure(void) { static dispatch_source_t s; if (s) return; s = dispatch_source_create(DISPATCH_SOURCE_TYPE_MEMORYPRESSURE, 0, DISPATCH_MEMORYPRESSURE_WARN | DISPATCH_MEMORYPRESSURE_CRITICAL, dispatch_get_main_queue()); dispatch_source_set_event_handler(s, ^{ shortOf((dispatch_source_get_data(s) & DISPATCH_MEMORYPRESSURE_CRITICAL) != 0); }); dispatch_resume(s); }
static BOOL readDo(NSString *what, NSDictionary *d) {
    if ([what isEqual:@"remember"]) { remembers = [d[@"on"] boolValue]; if (remembers) readSoon(); feelPressure(); }
    else if ([what isEqual:@"onlyhere"]) onlyHere = [d[@"on"] boolValue];
    // Switching it on is free. Switching it off is asked by the window, as nothing on a page or in a feature may do that.
    else if ([what isEqual:@"local"]) { if ([d[@"on"] boolValue]) tell(@{ @"k": @"local", @"v": @"on" }); else if (onlyHere) { NSAlert *a = [NSAlert new]; a.messageText = @"Let online models be used again?"; a.informativeText = @"What you ask, and the text of pages you ask about, can then leave this Mac: to Claude, ChatGPT or whichever model you choose."; [a addButtonWithTitle:@"Allow"]; [a addButtonWithTitle:@"Keep It on This Mac"]; [a beginSheetModalForWindow:window completionHandler:^(NSModalResponse r) { if (r == NSAlertFirstButtonReturn) tell(@{ @"k": @"local", @"v": @"" }); }]; } }
    else if ([what isEqual:@"costs"]) costs(words(d[@"tag"]));
    else if (trying() && [what isEqual:@"tight!"]) shortOf([d[@"much"] boolValue]);
    else return NO; return YES;
}
