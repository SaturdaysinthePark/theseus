// Passwords of another browser. They come only when the person ticked them, and go from its file straight into the Mac's Keychain: never onto the disk,
// to the interface, a feature or a model. Only how many there were is said. Nothing that is saved here already is ever changed.
static NSArray<NSDictionary *> *extsIn(NSArray<NSString *> *homes); static void extOffer(NSString *name, NSArray<NSDictionary *> *all, BOOL alone); static BOOL can_ext(void); static id parsed(NSData *b); static NSString *extCalled(NSString *at, NSDictionary *m, NSString *id);
static void showVault(void) { vaultList = vaultList ?: [TinyVault new]; prove_(@"see your saved passwords", ^{ [vaultList show]; }); }
typedef struct { NSInteger here, same, other, shut, bare, refused, broken, sealed; } Moved;
// The browser may have its file open and locked, so a copy is read, in a folder that only this person can open. What matters in it is still locked.
static BOOL inCopy(NSString *file, void (^with)(sqlite3 *db)) {
    NSFileManager *m = NSFileManager.defaultManager; NSString *t = [NSTemporaryDirectory() stringByAppendingPathComponent:NSUUID.UUID.UUIDString], *to = [t stringByAppendingPathComponent:@"l"]; if (![m createDirectoryAtPath:t withIntermediateDirectories:YES attributes:@{ NSFilePosixPermissions: @0700 } error:nil]) return NO;
    BOOL ok = [m copyItemAtPath:file toPath:to error:nil]; for (NSString *x in @[@"-wal", @"-shm", @"-journal"]) [m copyItemAtPath:[file stringByAppendingString:x] toPath:[to stringByAppendingString:x] error:nil];
    sqlite3 *db = NULL; ok = ok && sqlite3_open_v2(to.UTF8String, &db, SQLITE_OPEN_READWRITE, NULL) == SQLITE_OK; if (ok) with(db); sqlite3_close(db); [m removeItemAtPath:t error:nil]; return ok;
}
// Adds what is in one file: {account, locked, at}, still locked. Left out is what has no password, where the person said never, and what is no web site.
static void loginsIn(NSString *file, NSMutableArray<NSDictionary *> *to, Moved *n) {
    if (![NSFileManager.defaultManager fileExistsAtPath:file]) return; __block BOOL read = NO; __block NSInteger bare = 0;
    BOOL ok = inCopy(file, ^(sqlite3 *db) { sqlite3_stmt *q = NULL; // Older files don't know when a password was changed.
        for (NSString *at in @[@"max(date_created,date_password_modified)", @"date_created", @"0"]) if (sqlite3_prepare_v2(db, [NSString stringWithFormat:@"SELECT origin_url,username_value,password_value,%@ FROM logins WHERE blacklisted_by_user=0 AND length(password_value)>0", at].UTF8String, -1, &q, NULL) == SQLITE_OK) break;
        if (!q) return; int s; while ((s = sqlite3_step(q)) == SQLITE_ROW) { const char *u = (const char *)sqlite3_column_text(q, 0), *name = (const char *)sqlite3_column_text(q, 1); NSURL *url = u ? [NSURL URLWithString:@(u) ?: @""] : nil; NSString *site = url ? siteOf(url) : @"", *user = name ? @(name) ?: @"" : @""; if (!site.length) { if ([url.scheme isEqual:@"http"]) bare++; continue; } if (user.length >= 300) continue;
            [to addObject:@{ @"account": [NSString stringWithFormat:@"%@ %@", site, user], @"locked": [NSData dataWithBytes:sqlite3_column_blob(q, 2) length:sqlite3_column_bytes(q, 2)], @"at": @(sqlite3_column_int64(q, 3)) }]; }
        read = s == SQLITE_DONE; sqlite3_finalize(q); });
    n->bare += bare; if (!ok || !read) n->broken++;
}
static NSMutableData *foxOpened(NSData *der, NSDictionary<NSData *, NSMutableData *> *keys);
// Opens one after the other and keeps it. Those of Firefox bring their keys along, and those of Safari are open already. The newest comes first, as one browser may know several for one name.
static void keepLogins(NSMutableArray<NSDictionary *> *all, NSData *key, Moved *n) {
    [all sortUsingComparator:^(NSDictionary *a, NSDictionary *b) { return [b[@"at"] compare:a[@"at"]]; }]; NSMutableSet *mine = [NSMutableSet new]; NSInteger left = all.count;
    for (NSDictionary *l in all) { left--; @autoreleasepool {
        NSMutableData *p = l[@"open"] ?: l[@"keys"] ? foxOpened(l[@"locked"], l[@"keys"]) : opened(l[@"locked"], key); if (p && !p.length) continue; BOOL odd = !p || p.length > 4000; const unsigned char *c = p.bytes; for (NSUInteger i = 0; !odd && i < p.length; i++) odd = c[i] < 32 || c[i] == 127;
        // What a wrong key makes of it is hardly ever text.
        if (!odd) odd = [[NSString alloc] initWithBytesNoCopy:p.mutableBytes length:p.length encoding:NSUTF8StringEncoding freeWhenDone:NO] == nil; if (odd) { n->shut++; if (p) [p resetBytesInRange:NSMakeRange(0, p.length)]; continue; }
        NSString *account = l[@"account"]; __block OSStatus s = 0; __block BOOL same = NO; void (^put)(void) = ^{ s = vaultAdd(SIGNINS, account, p); if (s == errSecDuplicateItem) same = [[readQuietly(account) dataUsingEncoding:NSUTF8StringEncoding] isEqual:p]; }; if (trying()) dispatch_sync(dispatch_get_main_queue(), put); else put(); [p resetBytesInRange:NSMakeRange(0, p.length)];
        if (s == errSecSuccess) { n->here++; [mine addObject:account]; } else if (s != errSecDuplicateItem) { n->refused++; if (s != errSecParam) { n->refused += left; return; } } else if (!same) n->other++; else if (![mine containsObject:account]) { n->same++; [mine addObject:account]; } } }
}
static void sayLogins(NSString *name, Moved n) {
    // Only Firefox can have them behind a word that the Mac doesn't know. It isn't asked for here: Firefox itself can hand them out.
    if (n.sealed) { note([NSString stringWithFormat:@"%@’s passwords can’t be opened from here", name], @"A primary password locks them. Export them there as a CSV file, then choose it here", @"Choose File…", @"Not Now", 0, ^(BOOL yes) { if (yes) csvPasswords(); }); if (!(n.here + n.same + n.other + n.shut + n.bare + n.refused + n.broken)) return; }
    NSMutableArray *l = [NSMutableArray new]; void (^say)(NSInteger, NSString *, NSString *) = ^(NSInteger k, NSString *one, NSString *more) { if (k) [l addObject:k == 1 ? one : [NSString stringWithFormat:more, (long)k]]; };
    say(n.other, @"1 skipped, as another one is saved for the same name", @"%ld skipped, as others are saved for the same names"); say(n.same, @"1 was here already", @"%ld were here already"); say(n.shut, @"1 couldn’t be opened", @"%ld couldn’t be opened"); say(n.bare, @"1 left out, as its site isn’t encrypted", @"%ld left out, as their sites aren’t encrypted"); say(n.refused, @"1 wasn’t taken by your Keychain", @"%ld weren’t taken by your Keychain"); if (n.broken) [l addObject:@"One list couldn’t be read"];
    NSString *more = [l componentsJoinedByString:@". "]; if (n.here) return note(n.here == 1 ? [NSString stringWithFormat:@"1 password from %@ is in your Keychain", name] : [NSString stringWithFormat:@"%ld passwords from %@ are in your Keychain", (long)n.here, name], more, @"Show", @"", 15, ^(BOOL yes) { if (yes) showVault(); });
    note([NSString stringWithFormat:l.count ? @"No new passwords from %@" : @"No passwords found in %@", name], more, @"", @"", 12, nil);
}
// For the tests: the boxes to tick in a sheet, and what the pretended Keychain has.
static BOOL movesDo(NSString *what, NSDictionary *d) {
    if (!trying()) return NO; NSString *say = nil; if ([what isEqual:@"kept?"]) say = vaultGet(SIGNINS, words(d[@"v"])) ?: @"none";
    else if ([what isEqual:@"ticks?"] || [what isEqual:@"tick!"]) { NSMutableArray *a = [NSMutableArray new], *q = [NSMutableArray arrayWithObject:window.attachedSheet.contentView ?: [NSView new]]; while (q.count) { NSView *x = q[0]; [q removeObjectAtIndex:0]; if ([x.identifier isEqual:@"tick"]) [a addObject:x]; [q addObjectsFromArray:x.subviews]; } if ([what isEqual:@"tick!"]) { NSUInteger n = [d[@"n"] unsignedIntegerValue]; if (n < a.count) [a[n] performClick:nil]; } NSMutableArray *l = [NSMutableArray new]; for (NSButton *b in a) [l addObject:[NSString stringWithFormat:@"%@%@", b.state == NSControlStateValueOn ? @"+" : @"-", b.title]]; say = l.count ? [l componentsJoinedByString:@"|"] : @"none"; }
    if (!say) return NO; tell(@{ @"k": @"answer", @"tag": @"debug", @"v": say }); return YES;
}
