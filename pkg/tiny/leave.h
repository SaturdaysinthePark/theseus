// Closing a tab that the chat is working in, or quitting while it works, asks first. What it did so far on a page stays done, and the rest
// wouldn't happen. The words come from the window itself, so that neither a page nor a feature can answer.
static NSInteger jobsOn; static BOOL sureToQuit;
static void ifSure(NSString *title, NSString *text, NSString *yes, void (^then)(void)) {
    if (window.attachedSheet) { NSBeep(); return; } NSAlert *a = [NSAlert new]; a.messageText = title; a.informativeText = text; [a addButtonWithTitle:@"Keep Working"]; [a addButtonWithTitle:yes]; a.buttons[1].hasDestructiveAction = YES;
    if (!trying()) { if (window.miniaturized) [window deminiaturize:nil]; [window makeKeyAndOrderFront:nil]; } [a beginSheetModalForWindow:window completionHandler:^(NSModalResponse r) { if (r == NSAlertSecondButtonReturn) then(); }];
}
static BOOL (*shutWas)(id, SEL, NSWindow *); static NSApplicationTerminateReply (*endWas)(id, SEL, NSApplication *); static void (*quitWas)(id, SEL, id);
// Whether to go. If not yet, it is asked, and a yes comes back here.
static BOOL mayQuit(void) {
    if (sureToQuit || !jobsOn) return YES;
    ifSure(@"Quit while the chat is working?", jobsOn > 1 ? [NSString stringWithFormat:@"It has %ld things going on. They stop where they are, and won’t go on by themselves next time.", (long)jobsOn] : @"It stops where it is, and won’t go on by itself next time.", @"Stop and Quit", ^{ sureToQuit = YES; [NSApp terminate:nil]; }); return NO;
}
static BOOL shut(id me, SEL s, NSWindow *w) { return w == window && !mayQuit() ? NO : shutWas(me, s, w); }
static NSApplicationTerminateReply endIt(id me, SEL s, NSApplication *a) { return mayQuit() ? endWas(me, s, a) : NSTerminateCancel; }
static void quitIt(id me, SEL s, id from) { if (mayQuit()) quitWas(me, s, from); }
static void guardLeaving(void) {
    Method m = class_getInstanceMethod([window.delegate class], @selector(windowShouldClose:)); if (m) shutWas = (void *)method_setImplementation(m, (IMP)shut);
    m = class_getInstanceMethod([NSApp.delegate class], @selector(applicationShouldTerminate:)); if (m) endWas = (void *)method_setImplementation(m, (IMP)endIt);
    m = class_getInstanceMethod([NSApp.delegate class], NSSelectorFromString(@"cmdQuit:")); if (m) quitWas = (void *)method_setImplementation(m, (IMP)quitIt);
}
static BOOL doLeave(NSString *what, NSDictionary *d, NSNumber *nr) {
    if ([what isEqual:@"jobs"]) jobsOn = [d[@"n"] integerValue];
    else if ([what isEqual:@"leaving"]) { NSString *t = words(d[@"title"]); if (t.length > 60) t = [[t substringToIndex:60] stringByAppendingString:@"…"]; ifSure(@"Close this tab while the chat is working in it?", [NSString stringWithFormat:@"%@What it already did there stays, and the rest won’t happen. It also goes on while you look at other tabs.", t.length ? [NSString stringWithFormat:@"“%@”. ", t] : @""], @"Stop and Close", ^{ tell(@{ @"k": @"leave", @"id": nr }); }); }
    // Taking pages out of the history can't be undone, so the window shows which ones.
    else if ([what isEqual:@"forgetting"]) { if (window.attachedSheet) { NSBeep(); tell(@{ @"k": @"forget", @"on": @NO }); return YES; } NSAlert *a = [NSAlert new]; a.messageText = words(d[@"title"]); a.informativeText = words(d[@"v"]); [a addButtonWithTitle:@"Remove"]; [a addButtonWithTitle:@"Cancel"]; a.buttons[0].hasDestructiveAction = YES; [a beginSheetModalForWindow:window completionHandler:^(NSModalResponse r) { tell(@{ @"k": @"forget", @"on": @(r == NSAlertFirstButtonReturn) }); }]; }
    else if (trying() && [what isEqual:@"quit!"]) [NSApp terminate:nil]; else if (trying() && [what isEqual:@"shut!"]) [window performClose:nil];
    else return NO; return YES;
}
