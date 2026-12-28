// Are saved passwords any good? They are looked at here, in the window's own part, and only what is wrong with them is said, never
// what they are. What the Keychain would ask about first is left out, so that nobody has to answer a question for each of them.
static NSString *readQuietly(NSString *account) { if (trying()) return vaultGet(SIGNINS, account);
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
    SecKeychainSetUserInteractionAllowed(false); NSString *p = vaultGet(SIGNINS, account); SecKeychainSetUserInteractionAllowed(true); return p;
#pragma clang diagnostic pop
}
static NSString *plainSite(NSString *account) { NSRange g = [account rangeOfString:@" "]; NSString *s = g.location == NSNotFound ? account : [account substringToIndex:g.location], *h = [NSURL URLWithString:s].host ?: s; return [h hasPrefix:@"www."] ? [h substringFromIndex:4] : h; }
static BOOL easy(NSString *p, NSString *account) {
    static NSSet *common; if (!common) common = [NSSet setWithArray:[@"password passw0rd password1 123456 1234567 12345678 123456789 1234567890 qwerty qwerty123 qwertyuiop abc123 111111 000000 123123 654321 letmein welcome admin iloveyou monkey dragon football baseball sunshine princess master shadow superman batman trustno1 login starwars whatever freedom hello charlie donald michael jordan hunter ashley bailey secret summer winter spring autumn asdfgh asdfghjkl zxcvbnm 1q2w3e4r 1qaz2wsx qazwsx passwort motdepasse contrasena changeme default guest access flower cheese computer internet pokemon naruto liverpool chelsea arsenal" componentsSeparatedByString:@" "]];
    NSString *l = p.lowercaseString, *bare = [l stringByTrimmingCharactersInSet:NSCharacterSet.letterCharacterSet.invertedSet], *site = [plainSite(account) componentsSeparatedByString:@"."].firstObject; if (p.length < 9 || [common containsObject:l] || [common containsObject:bare]) return YES;
    if ([l rangeOfCharacterFromSet:NSCharacterSet.decimalDigitCharacterSet.invertedSet].location == NSNotFound) return YES; NSMutableSet *kinds = [NSMutableSet new]; for (NSUInteger i = 0; i < l.length; i++) [kinds addObject:@([l characterAtIndex:i])]; return kinds.count < 5 || (p.length < 14 && site.length > 3 && [l containsString:site]);
}
// What is to be said of each: account, then words. `shut` is how many couldn't be looked at.
static NSDictionary<NSString *, NSString *> *weigh(NSArray<NSString *> *all, NSInteger *shut) {
    NSMutableDictionary<NSString *, NSMutableArray *> *same = [NSMutableDictionary new]; NSMutableDictionary *out = [NSMutableDictionary new]; NSMutableSet *bad = [NSMutableSet new]; *shut = 0;
    for (NSString *a in all) { NSString *p = readQuietly(a); if (!p.length) { (*shut)++; continue; } if (!same[p]) same[p] = [NSMutableArray new]; [same[p] addObject:a]; if (easy(p, a)) [bad addObject:a]; }
    // The same password for two names of one site, or for a.example.com and example.com, isn't one that a stranger's site could lose.
    for (NSString *p in same) { NSMutableSet *sites = [NSMutableSet new]; for (NSString *a in same[p]) [sites addObject:owned(plainSite(a))]; if (sites.count > 1) for (NSString *a in same[p]) out[a] = [NSString stringWithFormat:@"Also used on %lu other %@", (unsigned long)sites.count - 1, sites.count == 2 ? @"site" : @"sites"]; }
    for (NSString *a in bad) out[a] = out[a] ? [out[a] stringByAppendingString:@", and easy to guess"] : @"Easy to guess"; return out;
}
// Where else this very password is used already, for the moment it is saved.
static NSString *usedToo(NSString *pass, NSString *account) { NSMutableOrderedSet *s = [NSMutableOrderedSet new]; NSString *mine = owned(plainSite(account)); for (NSString *a in signIns()) { NSString *h = plainSite(a); if ([owned(h) isEqual:mine] || ![readQuietly(a) isEqual:pass]) continue; [s addObject:h]; } if (!s.count) return @""; NSArray *l = s.array; return l.count == 1 ? l[0] : l.count == 2 ? [NSString stringWithFormat:@"%@ and %@", l[0], l[1]] : [NSString stringWithFormat:@"%@ and %lu more", l[0], (unsigned long)l.count - 1]; }
