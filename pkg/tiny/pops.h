// Windows that pages open. One press may open one, as sign-ins need that, and pages for ads live on it: any press, also on nothing, opens theirs.
// So it counts what was pressed and where the window leads: a link that goes there or a button may, a press on nothing or on a link to somewhere else
// may not, and what EasyList knows as a pop-up never does. The person can open it all the same.
static NSMutableDictionary<NSNumber *, NSDictionary *> *pressed_, *opened_; static BOOL popsStopped = YES; static NSSet<NSString *> *popsFree; static NSDictionary *lastShield;
static NSString *listText(void) { const char *t = getenv("TINY_LISTS"); NSString *f = trying() ? (t ? [@(t) stringByAppendingString:@"/easylist.txt"] : nil) : words(lastShield[@"dir"]).length ? [lastShield[@"dir"] stringByAppendingPathComponent:@"ads.txt"] : nil; return f; }
// The rules for windows, taken out of the list once, and again when it is a newer one.
static NSMutableSet<NSString *> *popHosts, *popLet; static NSMutableArray<NSArray *> *popSigns; static NSDate *popsOf;
static void readPops(void) {
    NSString *f = listText(); NSDate *when = f ? [NSFileManager.defaultManager attributesOfItemAtPath:f error:nil].fileModificationDate : nil; if (!when || [when isEqual:popsOf]) return; popsOf = when; popHosts = [NSMutableSet new]; popLet = [NSMutableSet new]; popSigns = [NSMutableArray new];
    // The helper that makes the rules has put these lines aside, so that the whole list needn't be read while a page waits.
    NSString *few = [f stringByAppendingString:@".pops"]; NSDate *made = [NSFileManager.defaultManager attributesOfItemAtPath:few error:nil].fileModificationDate; if (made && [made compare:when] != NSOrderedAscending) f = few;
    [[NSString stringWithContentsOfFile:f encoding:NSUTF8StringEncoding error:nil] enumerateLinesUsingBlock:^(NSString *l, BOOL *s) { if (![l containsString:@"popup"] || [l hasPrefix:@"!"] || [l containsString:@"##"]) return; NSRange d = [l rangeOfString:@"$" options:NSBackwardsSearch]; if (d.location == NSNotFound) return; NSArray *how = [[l substringFromIndex:d.location + 1] componentsSeparatedByString:@","]; if (![how containsObject:@"popup"]) return; NSString *p = [l substringToIndex:d.location]; BOOL let = [p hasPrefix:@"@@"]; if (let) p = [p substringFromIndex:2]; NSArray *on = nil; for (NSString *o in how) if ([o hasPrefix:@"domain="]) on = [[o substringFromIndex:7] componentsSeparatedByString:@"|"];
        NSString *h = [p hasPrefix:@"||"] ? [p substringFromIndex:2] : @""; if ([h hasSuffix:@"^"]) h = [h substringToIndex:h.length - 1]; if (!on && plainHost(h)) { [let ? popLet : popHosts addObject:h]; return; }
        // As a pattern: * is anything, ^ what parts an address, | an end of it.
        NSMutableString *r = [NSMutableString new]; NSUInteger i = 0; if ([p hasPrefix:@"||"]) { [r appendString:@"^https?://([^/]+\\.)?"]; i = 2; } else if ([p hasPrefix:@"|"]) { [r appendString:@"^"]; i = 1; } for (; i < p.length; i++) { unichar c = [p characterAtIndex:i]; if (c == '*') [r appendString:@".*"]; else if (c == '^') [r appendString:@"([^A-Za-z0-9_.%-]|$)"]; else if (c == '|' && i == p.length - 1) [r appendString:@"$"]; else [r appendString:[NSRegularExpression escapedPatternForString:[NSString stringWithCharacters:&c length:1]]]; }
        NSRegularExpression *x = p.length > 3 ? [NSRegularExpression regularExpressionWithPattern:r options:NSRegularExpressionCaseInsensitive error:nil] : nil; if (x) [popSigns addObject:@[x, @(let), on ?: @[]]]; }];
}
static BOOL under_set(NSSet *s, NSString *h) { for (NSString *x = h; x.length;) { if ([s containsObject:x]) return YES; NSRange r = [x rangeOfString:@"."]; if (r.location == NSNotFound) return NO; x = [x substringFromIndex:r.location + 1]; } return NO; }
static BOOL knownPop(NSURL *u, NSString *from) {
    NSArray *free = [lastShield[@"free"] isKindOfClass:NSArray.class] ? lastShield[@"free"] : @[]; if (!u.host.length || (lastShield && ![lastShield[@"on"] boolValue]) || under_set([NSSet setWithArray:free], from)) return NO; readPops(); NSString *h = u.host.lowercaseString, *all = u.absoluteString; if (under_set(popLet, h)) return NO; BOOL hit = under_set(popHosts, h);
    for (NSArray *s in popSigns) { if (hit && ![s[1] boolValue]) continue; NSArray *on = s[2]; if (on.count) { BOOL here = NO, bar = NO, only = NO; for (NSString *d in on) { BOOL no = [d hasPrefix:@"~"]; NSString *x = no ? [d substringFromIndex:1] : d; BOOL is = [from isEqual:x] || [from hasSuffix:[@"." stringByAppendingString:x]]; if (no) bar |= is; else { only = YES; here |= is; } } if (bar || (only && !here)) continue; } if ([(NSRegularExpression *)s[0] firstMatchInString:all options:0 range:NSMakeRange(0, all.length)]) { if ([s[1] boolValue]) return NO; hit = YES; } } return hit;
}
static BOOL sameSite(NSString *a, NSString *b) { return a.length && b.length && [owned(a.lowercaseString) isEqual:owned(b.lowercaseString)]; }
static BOOL goesTo(NSDictionary *press, NSURL *u) { NSURL *l = [NSURL URLWithString:words(press[@"href"])]; if (!l || !u) return NO; return [[l.absoluteString componentsSeparatedByString:@"#"][0] isEqual:[u.absoluteString componentsSeparatedByString:@"#"][0]] || sameSite(l.host, u.host); }
// Why a window that would lead there isn't opened, or nil.
static NSString *isPop(NSNumber *from, NSURL *u) {
    NSString *here = views[from].URL.host.lowercaseString ?: @""; if (!popsStopped || under_set(popsFree, here)) return nil; if (knownPop(u, here)) return @"list"; NSDictionary *p = pressed_[from]; if (!p || sameSite(here, u.host)) return nil; NSString *on = words(p[@"on"]); if ([on isEqual:@"button"]) return nil; if ([on isEqual:@"link"]) return !u.host.length || goesTo(p, u) ? nil : @"link"; return @"nothing";
}
static void saidPop(NSNumber *from, NSURL *u, BOOL here) {
    if (from.integerValue != front) return; NSTimeInterval now = NSDate.timeIntervalSinceReferenceDate; if (now - told_ < 8) return; told_ = now; BOOL web_ = [@[@"http", @"https"] containsObject:u.scheme.lowercaseString ?: @""];
    note(@"Pop-up blocked", web_ ? [NSString stringWithFormat:@"It leads to %@", u.host] : @"It didn’t say where it leads", web_ ? @"Open" : @"", @"", 7, web_ ? ^(BOOL y) { if (!y) return; if (here) { spent[from] = @0; opened_[from] = nil; [views[from] loadRequest:[NSURLRequest requestWithURL:u]]; } else tell(@{ @"k": @"behind", @"v": u.absoluteString, @"from": from, @"front": @YES }); } : nil);
}
static void popped(NSNumber *nr, NSNumber *from) { opened_ = opened_ ?: [NSMutableDictionary new]; opened_[nr] = @{ @"from": from, @"at": @(NSDate.timeIntervalSinceReferenceDate) }; }
// A window that came harmlessly and jumps to an ad right after. And a page that opens what was wanted in a new window, and goes to an ad itself. YES when it must not.
static BOOL jumps(NSNumber *nr, WKNavigationAction *a) {
    if (!popsStopped || !a.request.URL.host.length || a.navigationType == WKNavigationTypeLinkActivated || a.navigationType == WKNavigationTypeBackForward || a.navigationType == WKNavigationTypeReload) return NO; NSURL *u = a.request.URL; NSTimeInterval now = NSDate.timeIntervalSinceReferenceDate; NSDictionary *o = opened_[nr];
    if (o && nr.integerValue >= 500000 && now - [o[@"at"] doubleValue] < 12) { NSNumber *from = o[@"from"]; NSString *here = views[from].URL.host.lowercaseString ?: @""; if (under_set(popsFree, here) || !knownPop(u, here)) return NO; saidPop(from, u, NO); [opened_ removeObjectForKey:nr]; dispatch_async(dispatch_get_main_queue(), ^{ tell(@{ @"k": @"shut", @"id": nr }); }); return YES; }
    NSString *here = views[nr].URL.host.lowercaseString ?: @""; if (nr.integerValue >= 500000 || !here.length || sameSite(here, u.host) || under_set(popsFree, here) || now - spent[nr].doubleValue > 2.5 || goesTo(pressed_[nr], u)) return NO; if (!knownPop(u, here) && ![words(pressed_[nr][@"on"]) isEqual:@"nothing"] && ![words(pressed_[nr][@"on"]) isEqual:@"link"]) return NO; saidPop(nr, u, YES); return YES;
}
static BOOL popsDo(NSString *what, NSDictionary *d) {
    if ([what isEqual:@"popups"]) { popsStopped = [d[@"on"] boolValue]; NSMutableSet *f = [NSMutableSet new]; for (id h in [d[@"free"] isKindOfClass:NSArray.class] ? d[@"free"] : @[]) if ([h isKindOfClass:NSString.class]) [f addObject:h]; popsFree = f; }
    else if (trying() && [what isEqual:@"pop??"]) tell(@{ @"k": @"answer", @"tag": @"debug", @"v": knownPop([NSURL URLWithString:words(d[@"v"])], words(d[@"from"])) ? @"known" : @"unknown" }); else return NO; return YES;
}
