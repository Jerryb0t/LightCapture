import AppKit
import AVFoundation
import Carbon

@main struct ActionSoundFeedbackTests {
    @MainActor static func main() throws {
        let c = Int64(kVK_ANSI_C), v = Int64(kVK_ANSI_V), a = Int64(kVK_ANSI_A)
        XCTAssert(ClipboardShortcut.match(keyCode:c, flags:.maskCommand, isRepeat:false) == .copy)
        XCTAssert(ClipboardShortcut.match(keyCode:v, flags:[.maskCommand,.maskAlphaShift], isRepeat:false) == .paste)
        XCTAssert(ClipboardShortcut.match(keyCode:c, flags:.maskCommand, isRepeat:true) == nil)
        XCTAssert(ClipboardShortcut.match(keyCode:v, flags:[.maskCommand,.maskShift], isRepeat:false) == nil)
        XCTAssert(ClipboardShortcut.match(keyCode:c, flags:[.maskCommand,.maskControl], isRepeat:false) == nil)
        XCTAssert(ClipboardShortcut.match(keyCode:v, flags:[.maskCommand,.maskAlternate], isRepeat:false) == nil)
        XCTAssert(ClipboardShortcut.match(keyCode:v, flags:[.maskCommand,.maskSecondaryFn], isRepeat:false) == nil)
        XCTAssert(ClipboardShortcut.match(keyCode:c, flags:[], isRepeat:false) == nil)
        XCTAssert(ClipboardShortcut.match(keyCode:a, flags:.maskCommand, isRepeat:false) == nil)
        let feedback = ActionSoundFeedback()
        XCTAssert(!feedback.observesShortcuts)
        feedback.stopShortcuts()
        // On machines without ChatGPT/Codex the feature remains silent.
        if let url = ActionSoundFeedback.notificationSoundURL() {
            let player = try AVAudioPlayer(contentsOf:url)
            XCTAssert(url.lastPathComponent == "codex-notification.wav" && player.duration > 0 && player.duration < 2)
            print("Verified local Codex WAV: \(player.duration) seconds, \(player.numberOfChannels) channels")
        } else { print("No Codex WAV on this computer (expected silent fallback)") }
        print("PASS: exact Command+C/V, Caps Lock, repeat, extra modifiers, no permission request by default")
    }

    static func XCTAssert(_ condition: @autoclosure () -> Bool, line: Int = #line) {
        precondition(condition(), "Unexpected shortcut or audio result at line \(line)")
    }
}
