// App.m - "Soft Serve.app", the installer. Modelled on Safety Curtain's App.m.
//
// The plugin folder ("Soft Serve", exactly what goes in Extra Effects) is carried
// inside this app at Contents/Resources/Soft Serve. Installing copies it into every
// Resolume folder found in Documents. Your own flavour files are never overwritten.
//
// Every button also works from a terminal:
//   "Soft Serve.app/Contents/MacOS/Soft Serve" --install | --uninstall | --status

#import <Cocoa/Cocoa.h>

static NSString *const kSiteURL = @"https://softserve.cold.fyi/";

// ---------------------------------------------------------------- where things are

static NSArray<NSString *> *Hosts(void) { return @[@"Resolume Arena", @"Resolume Avenue"]; }
static NSString *HostDir(NSString *host) {
    return [[NSHomeDirectory() stringByAppendingPathComponent:@"Documents"] stringByAppendingPathComponent:host];
}
static NSString *InstallDir(NSString *host) {
    return [HostDir(host) stringByAppendingPathComponent:@"Extra Effects/Soft Serve"];
}
static NSString *Payload(void) {
    return [NSBundle.mainBundle.resourcePath stringByAppendingPathComponent:@"Soft Serve"];
}
static NSString *PayloadVersion(void) {
    return [NSBundle.mainBundle objectForInfoDictionaryKey:@"CFBundleShortVersionString"] ?: @"?";
}
static BOOL Exists(NSString *path) { return [NSFileManager.defaultManager fileExistsAtPath:path]; }

static NSArray<NSString *> *FoundHosts(void) {      // Resolume products that have a Documents folder
    NSMutableArray *a = [NSMutableArray array];
    for (NSString *h in Hosts()) if (Exists(HostDir(h))) [a addObject:h];
    return a;
}
static NSArray<NSString *> *InstalledHosts(void) {
    NSMutableArray *a = [NSMutableArray array];
    for (NSString *h in Hosts()) if (Exists([InstallDir(h) stringByAppendingPathComponent:@"SoftServe.bundle"])) [a addObject:h];
    return a;
}
static NSString *InstalledVersion(NSString *host) {
    NSString *plist = [InstallDir(host) stringByAppendingPathComponent:@"SoftServe.bundle/Contents/Info.plist"];
    return [NSDictionary dictionaryWithContentsOfFile:plist][@"CFBundleShortVersionString"];
}
static NSUInteger OwnFlavourFiles(void) {
    NSUInteger n = 0;
    for (NSString *h in InstalledHosts()) {
        NSString *dir = [InstallDir(h) stringByAppendingPathComponent:@"Flavours"];
        for (NSString *f in [NSFileManager.defaultManager contentsOfDirectoryAtPath:dir error:NULL])
            if ([f.pathExtension.lowercaseString isEqualToString:@"txt"]) n++;
    }
    return n;
}
static BOOL ResolumeRunning(void) {
    for (NSRunningApplication *app in NSWorkspace.sharedWorkspace.runningApplications) {
        NSString *b = app.bundleIdentifier ?: @"";
        if ([b hasPrefix:@"com.resolume.arena"] || [b hasPrefix:@"com.resolume.avenue"]) return YES;
    }
    return NO;
}
static NSString *const kQuitFirst = @"Quit Resolume first, then try again.";
static NSString *const kNoAccess =
    @"Soft Serve couldn't write to your Documents folder. Allow it in System Settings - "
    @"Privacy & Security - Files and Folders, then try again.";

// ---------------------------------------------------------------- actions (return nil on success, or a message)

static NSString *Install(void) {
    if (ResolumeRunning()) return kQuitFirst;
    NSFileManager *fm = NSFileManager.defaultManager;
    if (!Exists(Payload())) return @"This copy of the app is incomplete. Download it again.";
    NSArray *hosts = FoundHosts();
    if (!hosts.count)
        return @"No Resolume folder was found in Documents. Open Resolume Arena or Avenue once, quit it, then try again.";
    for (NSString *host in hosts) {
        NSString *dest = InstallDir(host);
        NSError *err = nil;
        if (![fm createDirectoryAtPath:[dest stringByAppendingPathComponent:@"Flavours"] withIntermediateDirectories:YES attributes:nil error:&err])
            return kNoAccess;
        for (NSString *item in [fm contentsOfDirectoryAtPath:Payload() error:NULL]) {
            if ([item isEqualToString:@"Flavours"]) continue;        // yours - never replaced
            NSString *to = [dest stringByAppendingPathComponent:item];
            [fm removeItemAtPath:to error:NULL];
            if (![fm copyItemAtPath:[Payload() stringByAppendingPathComponent:item] toPath:to error:&err]) return kNoAccess;
        }
    }
    return nil;
}

static NSString *Uninstall(void) {
    if (ResolumeRunning()) return kQuitFirst;
    NSFileManager *fm = NSFileManager.defaultManager;
    for (NSString *host in Hosts()) {
        NSString *dir = InstallDir(host);
        if (!Exists(dir)) continue;
        NSURL *url = [NSURL fileURLWithPath:dir];
        if (![fm trashItemAtURL:url resultingItemURL:NULL error:NULL]) return kNoAccess;   // the Trash, so flavours can be fished out
    }
    return nil;
}

static NSString *StatusText(void) {
    NSMutableArray *lines = [NSMutableArray array];
    NSArray *found = FoundHosts();
    if (!found.count) [lines addObject:@"No Resolume folder found in Documents."];
    for (NSString *h in found) {
        NSString *v = InstalledVersion(h);
        NSString *name = [h stringByReplacingOccurrencesOfString:@"Resolume " withString:@""];
        [lines addObject:v ? [NSString stringWithFormat:@"%@: installed (version %@)", name, v]
                           : [NSString stringWithFormat:@"%@: not installed", name]];
    }
    NSUInteger own = OwnFlavourFiles();
    if (InstalledHosts().count)
        [lines addObject:own ? [NSString stringWithFormat:@"Your Flavours folder has %lu tub file%@.", (unsigned long)own, own == 1 ? @"" : @"s"]
                             : @"Your Flavours folder is empty. Keep this one fills it."];
    return [lines componentsJoinedByString:@"\n"];
}

// ---------------------------------------------------------------- window

@interface AppDelegate : NSObject <NSApplicationDelegate, NSWindowDelegate>
@property NSWindow *window;
@property NSTextField *status;
@property NSButton *installButton, *uninstallButton, *flavoursButton;
@end

@implementation AppDelegate

- (NSButton *)button:(NSString *)title action:(SEL)action {
    NSButton *b = [NSButton buttonWithTitle:title target:self action:action];
    b.bezelStyle = NSBezelStyleRounded;
    b.controlSize = NSControlSizeLarge;
    return b;
}

- (NSStackView *)row:(NSArray<NSView *> *)views {
    NSStackView *row = [NSStackView stackViewWithViews:views];
    row.orientation = NSUserInterfaceLayoutOrientationHorizontal;
    row.distribution = NSStackViewDistributionFillEqually;
    row.spacing = 10;
    return row;
}

- (void)applicationDidFinishLaunching:(NSNotification *)note {
    NSMenu *bar = [NSMenu new], *appMenu = [NSMenu new];
    NSMenuItem *appItem = [NSMenuItem new];
    [bar addItem:appItem];
    [appMenu addItemWithTitle:@"Quit Soft Serve" action:@selector(terminate:) keyEquivalent:@"q"];
    appItem.submenu = appMenu;
    NSApp.mainMenu = bar;

    NSImageView *icon = [NSImageView imageViewWithImage:NSApp.applicationIconImage];
    [icon.widthAnchor constraintEqualToConstant:84].active = YES;
    [icon.heightAnchor constraintEqualToConstant:84].active = YES;

    NSTextField *title = [NSTextField labelWithString:@"Soft Serve"];
    title.font = [NSFont systemFontOfSize:24 weight:NSFontWeightBold];
    NSTextField *tag = [NSTextField labelWithString:
        [NSString stringWithFormat:@"A living gradient for Resolume - version %@", PayloadVersion()]];
    tag.textColor = NSColor.secondaryLabelColor;

    self.status = [NSTextField wrappingLabelWithString:@""];
    self.status.textColor = NSColor.secondaryLabelColor;
    self.status.alignment = NSTextAlignmentCenter;

    self.installButton = [self button:@"Install" action:@selector(install:)];
    self.installButton.keyEquivalent = @"\r";
    self.flavoursButton = [self button:@"Flavours Folder" action:@selector(openFlavours:)];
    NSButton *site = [self button:@"Make Flavours" action:@selector(openSite:)];
    self.uninstallButton = [self button:@"Uninstall..." action:@selector(uninstall:)];

    NSStackView *pair = [self row:@[self.flavoursButton, site]];
    NSStackView *stack = [NSStackView stackViewWithViews:@[
        icon, title, tag, self.status, self.installButton, pair, self.uninstallButton ]];
    stack.orientation = NSUserInterfaceLayoutOrientationVertical;
    stack.alignment = NSLayoutAttributeCenterX;
    stack.spacing = 12;
    stack.edgeInsets = NSEdgeInsetsMake(28, 32, 28, 32);
    [stack setCustomSpacing:4 afterView:title];
    [stack setCustomSpacing:18 afterView:tag];
    [stack setCustomSpacing:20 afterView:self.status];
    for (NSView *v in @[self.installButton, self.uninstallButton, pair, self.status])
        [v.widthAnchor constraintEqualToConstant:336].active = YES;

    self.window = [[NSWindow alloc] initWithContentRect:NSMakeRect(0, 0, 400, 420)
                                              styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable | NSWindowStyleMaskMiniaturizable
                                                backing:NSBackingStoreBuffered defer:NO];
    self.window.title = @"Soft Serve";
    self.window.appearance = [NSAppearance appearanceNamed:NSAppearanceNameDarkAqua];
    self.window.contentView = stack;
    self.window.delegate = self;
    self.window.releasedWhenClosed = NO;
    [self.window setContentSize:stack.fittingSize];
    [self.window center];
    [self refresh];
    [self.window makeKeyAndOrderFront:nil];
    [NSApp activateIgnoringOtherApps:YES];
}

- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication *)app { return YES; }
- (void)windowDidBecomeKey:(NSNotification *)note { [self refresh]; }

- (void)refresh {
    NSArray *installed = InstalledHosts();
    BOOL any = installed.count > 0;
    BOOL current = any;
    for (NSString *h in FoundHosts()) if (![InstalledVersion(h) isEqualToString:PayloadVersion()]) current = NO;
    self.status.stringValue = StatusText();
    self.installButton.title = !any ? @"Install" : (current ? @"Reinstall" : [NSString stringWithFormat:@"Update to %@", PayloadVersion()]);
    self.uninstallButton.enabled = any;
    self.flavoursButton.enabled = any;
}

- (void)say:(NSString *)message detail:(NSString *)detail {
    NSAlert *a = [NSAlert new];
    a.messageText = message;
    a.informativeText = detail ?: @"";
    [a beginSheetModalForWindow:self.window completionHandler:nil];
}
- (void)finish:(NSString *)error done:(NSString *)done detail:(NSString *)detail {
    [self refresh];
    if (error) [self say:@"That didn't work" detail:error];
    else if (done) [self say:done detail:detail];
}

- (void)install:(id)sender {
    [self finish:Install() done:@"Installed"
          detail:@"Open Resolume. Soft Serve is under Sources. Drop it in a clip and turn the Flavour knob."];
}
- (void)uninstall:(id)sender {
    NSAlert *a = [NSAlert new];
    a.messageText = @"Uninstall Soft Serve?";
    NSUInteger own = OwnFlavourFiles();
    a.informativeText = own
        ? @"The plugin folder goes to the Trash, and your own flavour files with it. They stay in the Trash until you empty it."
        : @"The plugin folder goes to the Trash.";
    [a addButtonWithTitle:@"Uninstall"];
    [a addButtonWithTitle:@"Cancel"];
    [a beginSheetModalForWindow:self.window completionHandler:^(NSModalResponse r) {
        if (r != NSAlertFirstButtonReturn) return;
        dispatch_async(dispatch_get_main_queue(), ^{
            [self finish:Uninstall() done:@"Uninstalled" detail:@"Nothing of Soft Serve is left in Resolume. You can delete this app too."];
        });
    }];
}
- (void)openFlavours:(id)sender {
    NSString *host = InstalledHosts().firstObject;
    if (!host) return;
    NSString *dir = [InstallDir(host) stringByAppendingPathComponent:@"Flavours"];
    [NSFileManager.defaultManager createDirectoryAtPath:dir withIntermediateDirectories:YES attributes:nil error:NULL];
    [NSWorkspace.sharedWorkspace openURL:[NSURL fileURLWithPath:dir]];
}
- (void)openSite:(id)sender { [NSWorkspace.sharedWorkspace openURL:[NSURL URLWithString:kSiteURL]]; }

@end

// ---------------------------------------------------------------- main

int main(int argc, const char *argv[]) {
    @autoreleasepool {
        NSString *flag = argc > 1 ? [NSString stringWithUTF8String:argv[1]] : @"";
        if ([flag hasPrefix:@"--"]) {       // terminal use
            NSString *err = nil;
            if ([flag isEqualToString:@"--install"]) err = Install();
            else if ([flag isEqualToString:@"--uninstall"]) err = Uninstall();
            else if ([flag isEqualToString:@"--status"]) printf("%s\n", StatusText().UTF8String);
            else err = @"Unknown option. Use --install, --uninstall or --status.";
            if (err) { fprintf(stderr, "%s\n", err.UTF8String); return 1; }
            return 0;
        }
        NSApplication *app = NSApplication.sharedApplication;
        AppDelegate *delegate = [AppDelegate new];
        app.delegate = delegate;
        [app setActivationPolicy:NSApplicationActivationPolicyRegular];
        [app run];
    }
    return 0;
}
