import AppKit
import AVFoundation
import Carbon

enum ClipboardShortcut: Equatable {
    case copy, paste

    static func match(keyCode: Int64, flags: CGEventFlags, isRepeat: Bool) -> Self? {
        let modifiers: CGEventFlags = [.maskCommand, .maskControl, .maskAlternate, .maskShift, .maskSecondaryFn]
        guard !isRepeat, flags.intersection(modifiers) == .maskCommand else { return nil }
        switch keyCode {
        case Int64(kVK_ANSI_C): return .copy
        case Int64(kVK_ANSI_V): return .paste
        default: return nil
        }
    }
}

@MainActor final class ActionSoundFeedback {
    static let screenshotKey = "screenshotSoundFeedback"
    static let clipboardKey = "clipboardShortcutSoundFeedback"
    private var tap: CFMachPort?
    private var source: CFRunLoopSource?
    private var player: AVAudioPlayer?
    private var lastPlayed = -Double.infinity
    var observesShortcuts: Bool { tap != nil }

    static func notificationSoundURL() -> URL? {
        let names = ["ChatGPT.app", "Codex.app"]
        let roots = [URL(fileURLWithPath: "/Applications"),
                     FileManager.default.homeDirectoryForCurrentUser.appendingPathComponent("Applications")]
        for root in roots {
            for name in names {
                let url = root.appendingPathComponent(name)
                    .appendingPathComponent("Contents/Resources/codex-notification.wav")
                if FileManager.default.isReadableFile(atPath: url.path) { return url }
            }
        }
        return nil
    }

    func play() {
        let now = ProcessInfo.processInfo.systemUptime
        guard now - lastPlayed >= 0.075 else { return }
        if player == nil, let url = Self.notificationSoundURL() { player = try? AVAudioPlayer(contentsOf: url) }
        guard let player else { return }
        player.currentTime = 0
        if player.play() { lastPlayed = now }
    }

    func screenshotCompleted(defaults: UserDefaults = .standard) {
        if defaults.object(forKey: Self.screenshotKey) == nil || defaults.bool(forKey: Self.screenshotKey) { play() }
    }

    // Listen-only: never suppress or modify key events, and never read the pasteboard.
    @discardableResult func startShortcuts() -> Bool {
        guard tap == nil else { return true }
        guard CGPreflightListenEventAccess() else { return false }
        let mask = CGEventMask(1) << CGEventType.keyDown.rawValue
        guard let created = CGEvent.tapCreate(tap: .cgSessionEventTap, place: .tailAppendEventTap,
                options: .listenOnly, eventsOfInterest: mask, callback: { _, type, event, context in
            let result = Unmanaged.passUnretained(event)
            guard let context else { return result }
            let owner = Unmanaged<ActionSoundFeedback>.fromOpaque(context).takeUnretainedValue()
            // This tap's source is installed only on the main run loop.
            MainActor.assumeIsolated {
                if type == .tapDisabledByTimeout || type == .tapDisabledByUserInput {
                    if let tap = owner.tap, CGPreflightListenEventAccess() { CGEvent.tapEnable(tap: tap, enable: true) }
                } else if type == .keyDown,
                   ClipboardShortcut.match(keyCode: event.getIntegerValueField(.keyboardEventKeycode),
                     flags: event.flags, isRepeat: event.getIntegerValueField(.keyboardEventAutorepeat) != 0) != nil {
                    // Playback runs after the tap returns, so it cannot block key delivery.
                    DispatchQueue.main.async { [weak owner] in
                        if owner?.observesShortcuts == true { owner?.play() }
                    }
                }
            }
            return result
        }, userInfo: Unmanaged.passUnretained(self).toOpaque()),
              let runSource = CFMachPortCreateRunLoopSource(kCFAllocatorDefault, created, 0) else { return false }
        tap = created
        source = runSource
        CFRunLoopAddSource(CFRunLoopGetMain(), runSource, .commonModes)
        CGEvent.tapEnable(tap: created, enable: true)
        return true
    }

    func stopShortcuts() {
        if let source { CFRunLoopRemoveSource(CFRunLoopGetMain(), source, .commonModes) }
        if let tap { CFMachPortInvalidate(tap) }
        source = nil
        tap = nil
    }
}
