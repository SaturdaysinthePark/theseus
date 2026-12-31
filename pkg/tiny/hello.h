// The first run: is there a model to talk to? Claude Code is looked for, fetched with its own installer once the person said yes, and
// does its own sign-in in the person's usual browser. Nothing of that sign-in but "yes" and the name of the plan is kept or told.
static NSTask *signing, *installing; static NSPipe *toSign; static NSString *setupTrouble = @"";
static NSString *claudeAt(void) { NSString *home = NSHomeDirectory(); NSArray *all = trying() && getenv("TINY_CLAUDE") ? @[@(getenv("TINY_CLAUDE"))] : @[[home stringByAppendingPathComponent:@".local/bin/claude"], @"/opt/homebrew/bin/claude", @"/usr/local/bin/claude"]; for (NSString *p in all) if ([NSFileManager.defaultManager isExecutableFileAtPath:p]) return p; return nil; }
// Starts a program and hands over what it said, on the main thread.
static NSTask *start_(NSString *path, NSArray *args, NSPipe *in, void (^then)(int code, NSString *said)) {
    NSTask *t = [NSTask new]; NSPipe *out = [NSPipe pipe]; t.executableURL = [NSURL fileURLWithPath:path]; t.arguments = args; t.currentDirectoryURL = [NSURL fileURLWithPath:NSTemporaryDirectory()]; t.standardOutput = out; t.standardError = out; t.standardInput = in ?: (id)NSFileHandle.fileHandleWithNullDevice;
    t.environment = @{ @"HOME": NSHomeDirectory(), @"USER": NSUserName(), @"LOGNAME": NSUserName(), @"SHELL": @"/bin/zsh", @"PATH": @"/opt/homebrew/bin:/usr/local/bin:/usr/bin:/bin:/usr/sbin:/sbin", @"TMPDIR": NSTemporaryDirectory(), @"LANG": @"en_US.UTF-8" };
    if (![t launchAndReturnError:nil]) { then(-1, @""); return nil; }
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{ NSData *d = [out.fileHandleForReading readDataToEndOfFile]; [t waitUntilExit]; NSString *s = [[NSString alloc] initWithData:d encoding:NSUTF8StringEncoding] ?: @""; dispatch_async(dispatch_get_main_queue(), ^{ then(t.terminationStatus, s); }); }); return t;
}
static void toldSetup(NSString *state, NSString *plan) { inFace([NSString stringWithFormat:@"__setup(%@)", json(@{ @"claude": state, @"plan": plan ?: @"", @"trouble": setupTrouble })]); }
static void lookSetup(void) {
    NSString *c = claudeAt(); tell(@{ @"k": @"claude", @"v": c ?: @"" });
    if (installing) return toldSetup(@"fetching", nil); if (signing) return toldSetup(@"signing", nil); if (!c) return toldSetup(@"none", nil);
    start_(c, @[@"auth", @"status", @"--json"], nil, ^(int code, NSString *said) { if (installing || signing) return; NSData *b = [said dataUsingEncoding:NSUTF8StringEncoding]; NSDictionary *v = b ? [NSJSONSerialization JSONObjectWithData:b options:0 error:nil] : nil; BOOL in = code == 0 && [v isKindOfClass:NSDictionary.class] && [v[@"loggedIn"] isKindOfClass:NSNumber.class] && [v[@"loggedIn"] boolValue]; if (in) setupTrouble = @""; toldSetup(in ? @"in" : @"out", in ? words(v[@"subscriptionType"]) : nil); });
}
static void signIn(void) {
    NSString *c = claudeAt(); if (signing || installing || !c) return; setupTrouble = @""; toSign = [NSPipe pipe]; __block BOOL ended = NO;
    NSTask *t = start_(c, @[@"auth", @"login"], toSign, ^(int code, NSString *said) { ended = YES; signing = nil; toSign = nil; if (code) setupTrouble = code == 15 ? @"" : @"The sign-in didn’t finish. Try again, or open Terminal and type claude."; lookSetup(); });
    if (!t || ended) return; signing = t; toldSetup(@"signing", nil);
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 600 * NSEC_PER_SEC), dispatch_get_main_queue(), ^{ if (signing == t) [t terminate]; });
}
static void fetchClaude(void) {
    if (installing || claudeAt()) return; NSAlert *a = [NSAlert new]; a.messageText = @"Install Claude Code?"; a.informativeText = @"Theseus talks to Claude through Claude Code, a free program by Anthropic that uses your Claude plan.\n\nThis fetches Anthropic’s own installer and runs it:\ncurl -fsSL https://claude.ai/install.sh | bash\n\nIt goes into your home folder and keeps itself up to date. After that, your browser opens so you can sign in."; [a addButtonWithTitle:@"Install"]; [a addButtonWithTitle:@"Not Now"];
    [a beginSheetModalForWindow:window completionHandler:^(NSModalResponse r) { if (r != NSAlertFirstButtonReturn || installing) return; setupTrouble = @""; NSString *how = trying() ? (getenv("TINY_INSTALL") ? @(getenv("TINY_INSTALL")) : @"exit 1") : @"set -o pipefail; curl -fsSL https://claude.ai/install.sh | bash"; __block BOOL ended = NO;
        NSTask *t = start_(@"/bin/bash", @[@"-c", how], nil, ^(int code, NSString *said) { ended = YES; installing = nil; if (claudeAt()) { tell(@{ @"k": @"claude", @"v": claudeAt() }); signIn(); } else { setupTrouble = @"It couldn’t be installed. Check your connection and try again."; lookSetup(); } });
        if (t && !ended) { installing = t; toldSetup(@"fetching", nil); } }];
}
// Some browsers show a code instead of coming back by themselves. It is typed into the window's own sheet.
static void signCode(void) { if (!toSign) return; NSAlert *a = [NSAlert new]; a.messageText = @"Paste the code from the sign-in page"; a.informativeText = @"Only if the page shows you one. It goes straight to Claude Code."; [a addButtonWithTitle:@"Continue"]; [a addButtonWithTitle:@"Cancel"]; NSSecureTextField *f = [[NSSecureTextField alloc] initWithFrame:NSMakeRect(0, 0, 280, 24)]; a.accessoryView = f; [a beginSheetModalForWindow:window completionHandler:^(NSModalResponse r) { NSString *s = [f.stringValue stringByTrimmingCharactersInSet:NSCharacterSet.whitespaceAndNewlineCharacterSet]; if (r == NSAlertFirstButtonReturn && s.length && toSign) [toSign.fileHandleForWriting writeData:[[s stringByAppendingString:@"\n"] dataUsingEncoding:NSUTF8StringEncoding] error:nil]; }]; [a.window makeFirstResponder:f]; }
static BOOL helloDo(NSString *what, NSDictionary *d) {
    if ([what isEqual:@"setup"]) { NSString *v = words(d[@"v"]); if ([v isEqual:@"install"]) fetchClaude(); else if ([v isEqual:@"signin"]) signIn(); else if ([v isEqual:@"code"]) signCode(); else if ([v isEqual:@"stop"]) [signing terminate]; else { lookSetup(); if (!trying() || getenv("TINY_LOCAL")) for (NSString *b in @[@"http://localhost:11434/v1", @"http://localhost:1234/v1"]) listModels(b, YES); } }
    else if (trying() && [what isEqual:@"sheet?"]) { NSMutableArray *a = [NSMutableArray new], *q = [NSMutableArray arrayWithObject:window.attachedSheet.contentView ?: [NSView new]]; while (q.count) { NSView *x = q[0]; [q removeObjectAtIndex:0]; if ([x isKindOfClass:NSTextField.class]) [a addObject:((NSTextField *)x).stringValue]; else if ([x isKindOfClass:NSTextView.class]) [a addObject:[@"notes: " stringByAppendingString:((NSTextView *)x).string]]; [q addObjectsFromArray:x.subviews]; } tell(@{ @"k": @"answer", @"tag": @"debug", @"v": window.attachedSheet ? [[a componentsJoinedByString:@" | "] stringByReplacingOccurrencesOfString:@"\n" withString:@" "] : @"none" }); }
    else if (trying() && [what isEqual:@"sheet.png"]) { NSView *x = window.attachedSheet.contentView; if (x) { NSBitmapImageRep *b = [x bitmapImageRepForCachingDisplayInRect:x.bounds]; [x cacheDisplayInRect:x.bounds toBitmapImageRep:b]; [[b representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:words(d[@"v"]) atomically:YES]; } }
    else if (trying() && [what isEqual:@"sheet!"]) { if (window.attachedSheet) [window endSheet:window.attachedSheet returnCode:[d[@"n"] intValue] ? NSAlertFirstButtonReturn + [d[@"n"] intValue] - 1 : [d[@"v"] boolValue] ? NSAlertFirstButtonReturn : NSAlertSecondButtonReturn]; }
    else return NO; return YES;
}
