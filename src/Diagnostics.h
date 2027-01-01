// What the game writes down about itself, and the report made from it. Foundation only, so the tests run it without a window.
// Everything stays in one folder (~/Library/Logs/Downhill). Nothing is ever sent anywhere.
//   trouble.log   the newest warnings, kept whether debug mode is on or off
//   trace.log     one line per event, only while debug mode is on
//   crash.txt     the last crash, with its stack
#pragma once
#import <Foundation/Foundation.h>
#include <atomic>
#include <cstdarg>
#include <csignal>
#include <ctime>
#include <execinfo.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>

namespace diag {
inline constexpr unsigned long long kLimit = 1
                                             << 20; // bytes in one file before it is rolled over; one old copy is kept
inline constexpr double kDebugFor = 7 * 86400., kKeepFor = 30 * 86400.;

inline std::atomic<bool> debugOn{false};
inline NSString* folder = nil;
inline NSString* lastRun = @"No earlier run on record";
inline int crashFile = -1;
inline char crashStack[65536];

struct Check {
    NSString* step;
    bool ok;
    NSString* says;
};

inline NSString* in(NSString* name) {
    return [folder stringByAppendingPathComponent:name];
}
inline dispatch_queue_t queue() {
    static dispatch_queue_t q = dispatch_queue_create("com.au12.downhill.diagnostics", DISPATCH_QUEUE_SERIAL);
    return q;
}
inline void flush() {
    dispatch_sync(queue(), ^{
                  });
}

// Takes out whatever could say who or where the player is. Runs on every line before it is written.
inline NSString* scrub(NSString* text) {
    NSMutableString* s = [text mutableCopy];
    auto swap = [&](NSString* pattern, NSString* with) {
        [s replaceOccurrencesOfString:pattern
                           withString:with
                              options:NSRegularExpressionSearch | NSCaseInsensitiveSearch
                                range:NSMakeRange(0, s.length)];
    };
    auto name = [&](NSString* word, NSString* with) {
        if (word.length > 2)
            swap([NSString
                     stringWithFormat:@"(?<![\\w])%@(?![\\w])", [NSRegularExpression escapedPatternForString:word]],
                 with);
    };
    swap(@"/Users/[^/\\s:\"']+", @"~");
    swap(@"[A-Z0-9._%+-]+@[A-Z0-9.-]+\\.[A-Z]{2,}", @"[email]");
    swap(@"(?<![\\w.])(?:\\d{1,3}\\.){3}\\d{1,3}(?![\\w.])", @"[address]");
    swap(@"(?<![\\w])(?:[0-9A-F]{2}[:-]){5}[0-9A-F]{2}(?![\\w])", @"[address]");
    swap(@"[0-9A-F]{8}-(?:[0-9A-F]{4}-){3}[0-9A-F]{12}", @"[id]");
    char host[256] = "";
    gethostname(host, sizeof host - 1);
    NSString* machine = [NSString stringWithUTF8String:host] ?: @"";
    name(machine, @"[computer]");
    name([machine componentsSeparatedByString:@"."].firstObject, @"[computer]");
    name(NSFullUserName(), @"[name]");
    name(NSUserName(), @"[name]");
    return s;
}

inline NSString* stamp() {
    timespec t;
    clock_gettime(CLOCK_REALTIME, &t);
    tm utc;
    gmtime_r(&t.tv_sec, &utc);
    return [NSString stringWithFormat:@"%04d-%02d-%02dT%02d:%02d:%02d.%03ldZ", utc.tm_year + 1900, utc.tm_mon + 1,
                                      utc.tm_mday, utc.tm_hour, utc.tm_min, utc.tm_sec, t.tv_nsec / 1000000];
}
inline void append(NSString* name, NSString* line) {
    NSString* path = in(name);
    struct stat info;
    if (!stat(path.fileSystemRepresentation, &info) && (unsigned long long)info.st_size > kLimit)
        rename(path.fileSystemRepresentation, [path stringByAppendingString:@".old"].fileSystemRepresentation);
    if (FILE* f = fopen(path.fileSystemRepresentation, "a")) {
        fprintf(f, "%s\n", line.UTF8String);
        fclose(f);
    }
}
inline void write(bool trouble, NSString* category, NSString* text) {
    if (!folder)
        return;
    const bool traced = debugOn.load();
    NSString* at = stamp();
    dispatch_async(queue(), ^{
      NSString* line = scrub(
          [NSString stringWithFormat:@"%@  %@  %@", at,
                                     [category stringByPaddingToLength:10 withString:@" " startingAtIndex:0], text]);
      if (trouble)
          append(@"trouble.log", line);
      if (traced)
          append(@"trace.log", trouble ? [line stringByAppendingString:@"  (trouble)"] : line);
    });
}
// An event. Costs one look at a flag while debug mode is off.
inline void log(NSString* category, NSString* format, ...) NS_FORMAT_FUNCTION(2, 3);
inline void log(NSString* category, NSString* format, ...) {
    if (!debugOn.load())
        return;
    va_list a;
    va_start(a, format);
    NSString* text = [[NSString alloc] initWithFormat:format arguments:a];
    va_end(a);
    write(false, category, text);
}
// Something that went wrong. Always kept.
inline void trouble(NSString* category, NSString* format, ...) NS_FORMAT_FUNCTION(2, 3);
inline void trouble(NSString* category, NSString* format, ...) {
    va_list a;
    va_start(a, format);
    NSString* text = [[NSString alloc] initWithFormat:format arguments:a];
    va_end(a);
    write(true, category, text);
}
inline NSString* read(NSString* name) {
    return [NSString stringWithContentsOfFile:in(name) encoding:NSUTF8StringEncoding error:nil] ?: @"";
}
inline NSArray<NSString*>* lines(NSString* name) {
    NSMutableArray* all = [NSMutableArray new];
    for (NSString* part in @[ [name stringByAppendingString:@".old"], name ])
        for (NSString* line in [read(part) componentsSeparatedByString:@"\n"])
            if (line.length)
                [all addObject:line];
    return all;
}

inline void setDebug(bool on) {
    if (!on)
        log(@"debug", @"off");
    debugOn = on;
    if (on) {
        [[NSString stringWithFormat:@"%.0f", NSDate.date.timeIntervalSince1970 + kDebugFor]
            writeToFile:in(@"debug-until")
             atomically:YES
               encoding:NSUTF8StringEncoding
                  error:nil];
        log(@"debug", @"on for a week");
    } else
        unlink(in(@"debug-until").fileSystemRepresentation);
}
inline void mark() {
    write(true, @"mark", @"The player marked this moment");
}
// Everything on record. Debug mode stays as it is.
inline void wipe() {
    dispatch_sync(queue(), ^{
      for (NSString* f in @[ @"trace.log", @"trace.log.old", @"trouble.log", @"trouble.log.old", @"crash.txt" ])
          unlink(in(f).fileSystemRepresentation);
    });
}

// Starts a session: says how the last one ended, and drops what is too old.
inline void open(NSString* where) {
    folder = where;
    NSFileManager* files = NSFileManager.defaultManager;
    [files createDirectoryAtPath:folder withIntermediateDirectories:YES attributes:nil error:nil];
    for (NSString* f in [files contentsOfDirectoryAtPath:folder error:nil]) {
        NSDate* changed = [files attributesOfItemAtPath:in(f) error:nil].fileModificationDate;
        if (changed && -changed.timeIntervalSinceNow > kKeepFor)
            unlink(in(f).fileSystemRepresentation);
    }
    debugOn = read(@"debug-until").doubleValue > NSDate.date.timeIntervalSince1970;
    NSString* crash = read(@"crash.pending");
    const bool unfinished = [files fileExistsAtPath:in(@"running")];
    if (crash.length) {
        [scrub(crash) writeToFile:in(@"crash.txt") atomically:YES encoding:NSUTF8StringEncoding error:nil];
        lastRun = [NSString stringWithFormat:@"Crashed: %@", [crash componentsSeparatedByString:@"\n"].firstObject];
        trouble(@"app", @"the last run crashed: %@", [crash componentsSeparatedByString:@"\n"].firstObject);
    } else if (unfinished) {
        lastRun = @"Stopped without closing (force quit, a power cut or a freeze)";
        trouble(@"app", @"the last run stopped without closing");
    } else if ([files fileExistsAtPath:in(@"closed")])
        lastRun = @"Closed normally";
    unlink(in(@"crash.pending").fileSystemRepresentation);
    unlink(in(@"closed").fileSystemRepresentation);
    [@"" writeToFile:in(@"running") atomically:NO encoding:NSUTF8StringEncoding error:nil];
}
inline void close() {
    if (!folder)
        return;
    log(@"app", @"closed");
    flush();
    rename(in(@"running").fileSystemRepresentation, in(@"closed").fileSystemRepresentation);
}

// Only calls that are safe inside a signal handler, apart from backtrace(), which watchCrashes() has loaded beforehand.
inline void onCrash(int sig) {
    const char* name = sig == SIGSEGV   ? "SIGSEGV, bad memory access\n"
                       : sig == SIGBUS  ? "SIGBUS, bad memory access\n"
                       : sig == SIGABRT ? "SIGABRT, the game gave up\n"
                       : sig == SIGILL  ? "SIGILL, bad instruction\n"
                       : sig == SIGFPE  ? "SIGFPE, bad arithmetic\n"
                                        : "SIGTRAP, a failed check\n";
    ssize_t wrote = ::write(crashFile, name, strlen(name));
    (void)wrote;
    void* frames[64];
    backtrace_symbols_fd(frames, backtrace(frames, 64), crashFile);
    signal(sig, SIG_DFL);
    raise(sig);
}
inline void watchCrashes() {
    crashFile = ::open(in(@"crash.pending").fileSystemRepresentation, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0600);
    if (crashFile < 0)
        return;
    void* warm[4];
    backtrace(warm, 4);
    stack_t spare{};
    spare.ss_sp = crashStack;
    spare.ss_size = sizeof crashStack;
    sigaltstack(&spare, nullptr);
    struct sigaction act {};
    act.sa_handler = onCrash;
    act.sa_flags = SA_ONSTACK;
    for (int sig : {SIGSEGV, SIGBUS, SIGABRT, SIGILL, SIGFPE, SIGTRAP})
        sigaction(sig, &act, nullptr);
}

// One Markdown file: what is wrong in plain words first, then the records it came from.
inline NSString* summary(NSString* version, NSArray<NSString*>* facts, const std::vector<Check>& checks) {
    flush();
    NSMutableString* s =
        [NSMutableString stringWithFormat:@"# Downhill %@ report\n\nMade %@.\n\n## Summary\n\n", version, stamp()];
    int bad = 0;
    for (const Check& c : checks)
        if (!c.ok) {
            bad++;
            [s appendFormat:@"- **Problem: %@.** %@\n", c.step, c.says];
        }
    if ([lastRun hasPrefix:@"Crashed"] || [lastRun hasPrefix:@"Stopped"]) {
        bad++;
        [s appendFormat:@"- **Problem: the last run didn't end well.** %@\n", lastRun];
    }
    if (!bad)
        [s appendString:@"- Nothing is wrong right now.\n"];
    [s appendFormat:@"- Last run: %@\n- Debug mode: %@\n\n## Check everything\n\n", lastRun,
                    debugOn.load() ? @"on" : @"off, so there is no timeline of what led up to this"];
    for (const Check& c : checks)
        [s appendFormat:@"- %@ %@: %@\n", c.ok ? @"OK" : @"PROBLEM", c.step, c.says];
    [s appendString:@"\n## This Mac\n\n"];
    for (NSString* f in facts)
        [s appendFormat:@"- %@\n", f];
    NSArray* worst = lines(@"trouble.log");
    [s appendString:@"\n## Newest trouble\n\n```\n"];
    for (NSString* line in
         [worst subarrayWithRange:NSMakeRange(worst.count - MIN(worst.count, 20), MIN(worst.count, 20))])
        [s appendFormat:@"%@\n", line];
    [s appendString:worst.count ? @"```\n" : @"none\n```\n"];
    return scrub(s);
}
inline NSString* report(NSString* version, NSArray<NSString*>* facts, const std::vector<Check>& checks) {
    NSMutableString* s = [summary(version, facts, checks) mutableCopy];
    NSString* crash = read(@"crash.txt");
    NSArray* events = lines(@"trace.log");
    [s appendFormat:@"\n## Last crash\n\n```\n%@\n```\n\n## Timeline\n\n```\n%@\n```\n", crash.length ? crash : @"none",
                    events.count ? [events componentsJoinedByString:@"\n"] : @"Debug mode was off."];
    [s appendString:
            @"\nLeft out of this file: your name, the name of your Mac, folder names that hold your name, email and "
            @"network addresses, and ID numbers.\n"];
    return s;
}
} // namespace diag
