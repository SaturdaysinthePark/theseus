// The window that offers a new version: the sign of the app beside what it is, what is new as points that can be read at a glance, and the choice below.
// It needs nothing of the browser, so it can be drawn by itself to see how it looks.
static NSTextField *newsLine(NSString *s, NSFont *f, NSColor *c, CGFloat wide) { NSTextField *t = [NSTextField wrappingLabelWithString:s]; t.font = f; t.textColor = c; t.selectable = NO; t.preferredMaxLayoutWidth = wide; NSSize z = [t.cell cellSizeForBounds:NSMakeRect(0, 0, wide, 4000)]; t.frame = NSMakeRect(0, 0, wide, ceil(z.height)); return t; }
// The notes of a release: headings, points and words. No links, as nothing there should lead away from the choice below.
static NSAttributedString *newsWords(NSString *md) {
    NSMutableAttributedString *out = [NSMutableAttributedString new]; CGFloat z = 13; NSCharacterSet *w = NSCharacterSet.whitespaceCharacterSet; md = [md stringByReplacingOccurrencesOfString:@"\r" withString:@""]; if (md.length > 8000) md = [[md substringToIndex:[md rangeOfComposedCharacterSequenceAtIndex:8000].location] stringByAppendingString:@"…"];
    for (NSString *l_ in [md componentsSeparatedByString:@"\n"]) { NSString *l = [l_ stringByTrimmingCharactersInSet:w]; if (!l.length) continue; BOOL head = NO, point = NO; while ([l hasPrefix:@"#"]) { head = YES; l = [l substringFromIndex:1]; } if (l.length > 4 && [l hasPrefix:@"**"] && [l hasSuffix:@"**"] && [l componentsSeparatedByString:@"**"].count == 3) { head = YES; l = [l substringWithRange:NSMakeRange(2, l.length - 4)]; } if ([l hasPrefix:@"- "] || [l hasPrefix:@"* "]) { point = YES; l = [l substringFromIndex:2]; } l = [l stringByTrimmingCharactersInSet:w]; if (!l.length) continue;
        NSAttributedStringMarkdownParsingOptions *o = [NSAttributedStringMarkdownParsingOptions new]; o.interpretedSyntax = NSAttributedStringMarkdownInterpretedSyntaxInlineOnlyPreservingWhitespace; NSAttributedString *a = [[NSAttributedString alloc] initWithMarkdownString:l options:o baseURL:nil error:nil] ?: [[NSAttributedString alloc] initWithString:l];
        NSMutableParagraphStyle *p = [NSMutableParagraphStyle new]; p.lineSpacing = 2; p.paragraphSpacing = head ? 5 : 7; if (head && out.length) p.paragraphSpacingBefore = 10; if (point) { p.headIndent = 15; p.tabStops = @[[[NSTextTab alloc] initWithTextAlignment:NSTextAlignmentLeft location:15 options:@{}]]; }
        NSDictionary *usual = @{ NSFontAttributeName: head ? [NSFont systemFontOfSize:11.5 weight:NSFontWeightSemibold] : [NSFont systemFontOfSize:z], NSForegroundColorAttributeName: head ? NSColor.secondaryLabelColor : NSColor.labelColor, NSParagraphStyleAttributeName: p }; NSMutableAttributedString *line = [[NSMutableAttributedString alloc] initWithString:point ? @"•\t" : @"" attributes:usual]; if (point) [line addAttribute:NSForegroundColorAttributeName value:NSColor.controlAccentColor range:NSMakeRange(0, 1)]; NSUInteger at = line.length; [line appendAttributedString:[[NSAttributedString alloc] initWithString:a.string attributes:usual]];
        [a enumerateAttribute:NSInlinePresentationIntentAttributeName inRange:NSMakeRange(0, a.length) options:0 usingBlock:^(NSNumber *v, NSRange r, BOOL *stop) { if (v.unsignedIntegerValue & NSInlinePresentationIntentStronglyEmphasized) [line addAttribute:NSFontAttributeName value:[NSFont systemFontOfSize:z weight:NSFontWeightSemibold] range:NSMakeRange(at + r.location, r.length)]; }];
        if (out.length) [out appendAttributedString:[[NSAttributedString alloc] initWithString:@"\n"]]; [out appendAttributedString:line]; }
    return out;
}
@interface TinyGround : NSView @end
@implementation TinyGround
- (BOOL)isFlipped { return YES; }
- (BOOL)wantsUpdateLayer { return YES; }
- (void)updateLayer { self.layer.cornerRadius = 10; self.layer.cornerCurve = kCACornerCurveContinuous; self.layer.backgroundColor = [NSColor.labelColor colorWithAlphaComponent:.055].CGColor; }
@end
// As high as they are, and scrolled from there on, so that the buttons are always in reach.
static NSView *newsList(NSString *md, CGFloat wide, CGFloat most) {
    NSAttributedString *t = newsWords(md); if (!t.length) return nil; NSTextView *v = [[NSTextView alloc] initWithFrame:NSMakeRect(0, 0, wide, 10)]; v.editable = NO; v.selectable = YES; v.drawsBackground = NO; v.textContainerInset = NSMakeSize(10, 12); v.verticallyResizable = YES; v.horizontallyResizable = NO; v.autoresizingMask = NSViewWidthSizable; v.textContainer.widthTracksTextView = YES; [v.textStorage setAttributedString:t]; [v.layoutManager ensureLayoutForTextContainer:v.textContainer];
    // The space after the last line is none that anybody needs.
    CGFloat high = ceil([v.layoutManager usedRectForTextContainer:v.textContainer].size.height) + 24; TinyGround *g = [[TinyGround alloc] initWithFrame:NSMakeRect(0, 0, wide, MIN(most, high))]; g.wantsLayer = YES; NSScrollView *s = [[NSScrollView alloc] initWithFrame:g.bounds]; [v setFrameSize:NSMakeSize(wide, high)]; s.hasVerticalScroller = high > most; s.drawsBackground = NO; s.borderType = NSNoBorder; s.documentView = v; s.accessibilityLabel = @"What’s new"; s.wantsLayer = YES; s.layer.cornerRadius = 10; [g addSubview:s]; return g;
}
@interface TinyNewsBox : NSPanel @end
@implementation TinyNewsBox
- (BOOL)canBecomeKeyWindow { return YES; }
- (void)take:(id)s { [self.sheetParent endSheet:self returnCode:NSAlertFirstButtonReturn]; }
- (void)later:(id)s { [self.sheetParent endSheet:self returnCode:NSAlertSecondButtonReturn]; }
- (void)cancelOperation:(id)s { [self later:s]; }
@end
static TinyNewsBox *newsBox(NSImage *icon, NSString *title, NSString *now, NSString *notes, NSString *foot) {
    CGFloat W = 480, in = 22, side = 56, x = in + side + 14, y = in; NSMutableArray<NSView *> *all = [NSMutableArray new]; void (^put)(NSView *, CGFloat, CGFloat) = ^(NSView *v, CGFloat x, CGFloat y) { [v setFrameOrigin:NSMakePoint(x, y)]; [all addObject:v]; };
    NSImageView *i = [[NSImageView alloc] initWithFrame:NSMakeRect(0, 0, side, side)]; i.image = icon; i.imageScaling = NSImageScaleProportionallyUpOrDown; i.accessibilityElement = NO; put(i, in - 3, y - 3);
    NSTextField *t = newsLine(title, [NSFont systemFontOfSize:17 weight:NSFontWeightSemibold], NSColor.labelColor, W - x - in), *n = newsLine(now, [NSFont systemFontOfSize:12.5], NSColor.secondaryLabelColor, W - x - in); CGFloat both = t.frame.size.height + 3 + n.frame.size.height, top = y + MAX(0, (side - 6 - both) / 2); put(t, x, top); put(n, x, top + t.frame.size.height + 3); y = MAX(y + side - 6, top + both) + 18;
    NSView *l = newsList(notes, W - 2 * in, 280); if (l) { NSTextField *h = newsLine(@"What’s new", [NSFont systemFontOfSize:12 weight:NSFontWeightSemibold], NSColor.secondaryLabelColor, W - 2 * in); put(h, in + 1, y); y += h.frame.size.height + 7; put(l, in, y); y += l.frame.size.height + 18; }
    TinyNewsBox *p = [[TinyNewsBox alloc] initWithContentRect:NSMakeRect(0, 0, W, 100) styleMask:NSWindowStyleMaskTitled backing:NSBackingStoreBuffered defer:YES]; p.releasedWhenClosed = NO; p.title = title;
    NSButton *go = [NSButton buttonWithTitle:@"Install and Restart" target:p action:@selector(take:)], *no = [NSButton buttonWithTitle:@"Later" target:p action:@selector(later:)]; go.keyEquivalent = @"\r"; no.keyEquivalent = @"\033"; for (NSButton *b in @[go, no]) { b.controlSize = NSControlSizeLarge; [b sizeToFit]; NSRect r = b.frame; r.size.width = MAX(b == no ? 84 : 0, r.size.width + 6); r.size.height = MAX(30, r.size.height); b.frame = r; }
    CGFloat gx = W - in - go.frame.size.width, nx = gx - 8 - no.frame.size.width; NSTextField *f = newsLine(foot, [NSFont systemFontOfSize:11.5], NSColor.secondaryLabelColor, nx - in - 14); CGFloat high = MAX(go.frame.size.height, f.frame.size.height); put(f, in + 1, y + (high - f.frame.size.height) / 2); put(no, nx, y + (high - no.frame.size.height) / 2); put(go, gx, y + (high - go.frame.size.height) / 2); y += high + in - 4;
    // From the top down: the content of a window counts from below.
    NSView *all_ = [[NSView alloc] initWithFrame:NSMakeRect(0, 0, W, y)]; for (NSView *v in all) { NSRect r = v.frame; r.origin.y = y - r.origin.y - r.size.height; v.frame = r; [all_ addSubview:v]; } p.contentView = all_; [p setContentSize:NSMakeSize(W, y)]; p.initialFirstResponder = go; return p;
}
