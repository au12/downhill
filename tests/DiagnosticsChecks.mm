// The records, the report and what stays out of them. Crashes a copy of itself on purpose.
#import "Diagnostics.h"
#include <cstdio>
#include <cstdlib>

static int bad = 0;
static void check(bool ok, const char* what) {
    printf("%s %s\n", ok ? "ok  " : "FAIL", what);
    bad += !ok;
}
static bool has(NSString* text, NSString* part) {
    return [text rangeOfString:part].location != NSNotFound;
}
int main(int argc, const char** argv) {
    @autoreleasepool {
        if (argc > 2) { // The copy that crashes.
            diag::open([NSString stringWithUTF8String:argv[2]]);
            diag::watchCrashes();
            abort();
        }
        NSString* dir = [NSTemporaryDirectory() stringByAppendingPathComponent:NSUUID.UUID.UUIDString];
        diag::open(dir);
        check(!diag::debugOn, "debug mode starts off");
        check(has(diag::lastRun, @"No earlier run"), "a first run says so");
        diag::log(@"test", @"quiet");
        diag::trouble(@"test", @"loud");
        diag::flush();
        check(!diag::lines(@"trace.log").count, "debug mode off writes no timeline");
        check(has(diag::read(@"trouble.log"), @"loud"), "trouble is kept with debug mode off");

        diag::setDebug(true);
        diag::log(@"test", @"ride %d", 7);
        diag::mark();
        diag::flush();
        check(has(diag::read(@"trace.log"), @"ride 7"), "debug mode on writes a timeline");
        check(has(diag::read(@"trace.log"), @"marked this moment"), "a moment can be marked");
        diag::close();
        diag::open(dir);
        check(diag::debugOn, "debug mode survives a restart");
        check(has(diag::lastRun, @"Closed normally"), "a normal close is recognized");
        [@"1" writeToFile:diag::in(@"debug-until") atomically:YES encoding:NSUTF8StringEncoding error:nil];
        diag::open(dir);
        check(!diag::debugOn, "debug mode switches itself off");
        check(has(diag::lastRun, @"Stopped without closing"), "a run that never closed is recognized");

        // One kind of private thing at a time.
        char host[256] = "";
        gethostname(host, sizeof host - 1);
        struct {
            NSString *text, *secret;
            const char* what;
        } cases[] = {{@"open /Users/casey/Downloads/a.mp4", @"casey", "home folders"},
                     {@"from casey.rider@example.com now", @"example.com", "email addresses"},
                     {@"at 192.168.4.20 now", @"192.168", "network addresses"},
                     {@"pad a4:5e:60:c1:02:fe", @"5e:60", "device addresses"},
                     {@"id 6F9619FF-8B86-D011-B42D-00C04FC964FF", @"8B86", "ID numbers"},
                     {[NSString stringWithFormat:@"user %@ here", NSUserName()], NSUserName(), "the user name"},
                     {[NSString stringWithFormat:@"on %s here", host], [NSString stringWithUTF8String:host],
                      "the computer's name"}};
        for (const auto& c : cases)
            check(!has(diag::scrub(c.text), c.secret), c.what);
        check([diag::scrub(@"tier 3, 1920x1080, 16.67 ms, version 0.1.0")
                  isEqual:@"tier 3, 1920x1080, 16.67 ms, version 0.1.0"],
              "ordinary numbers are left alone");

        // Break something, then ask the report what happened.
        NSTask* copy = [NSTask new];
        copy.executableURL = [NSURL fileURLWithPath:[NSString stringWithUTF8String:argv[0]].stringByStandardizingPath];
        copy.arguments = @[ @"--crash", dir ];
        [copy launchAndReturnError:nil];
        [copy waitUntilExit];
        check(copy.terminationReason == NSTaskTerminationReasonUncaughtSignal, "the copy crashed");
        diag::open(dir);
        std::vector<diag::Check> checks = {{@"Graphics", true, @"fine"},
                                           {@"Replay folder", false, @"can't be written to"}};
        NSString* text = diag::report(@"9.9.9", @[ @"Mac: test" ], checks);
        NSString* top = [text componentsSeparatedByString:@"## Check everything"].firstObject;
        check(has(top, @"Crashed: SIGABRT"), "the summary names the crash");
        check(has(top, @"Problem: Replay folder"), "the summary names what failed");
        check(has(text, @"main"), "the crash has a readable stack");

        diag::setDebug(true);
        NSString* filler = [@"" stringByPaddingToLength:4000 withString:@"snow " startingAtIndex:0];
        for (int i = 0; i < 900; i++)
            diag::log(@"test", @"%@", filler);
        diag::flush();
        unsigned long long size = 0;
        for (NSString* f in [NSFileManager.defaultManager contentsOfDirectoryAtPath:dir error:nil])
            size += [NSFileManager.defaultManager attributesOfItemAtPath:diag::in(f) error:nil].fileSize;
        check(size < 3 * diag::kLimit, "the records can't fill a disk");
        diag::wipe();
        check(!diag::lines(@"trace.log").count && !diag::read(@"crash.txt").length, "the records can be deleted");
        [NSFileManager.defaultManager removeItemAtPath:dir error:nil];
        printf("%s\n", bad ? "DIAGNOSTICS FAILED" : "diagnostics: all good");
    }
    return bad ? 1 : 0;
}
