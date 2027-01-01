# Troubleshooting

Start with **Help > Check Everything**. It goes through what a ride needs (graphics chip, game files, sound, controller, replay folder, free space) and says in plain words what to do about anything that fails.

| What you see | What to do |
| --- | --- |
| The installer says it can't be installed on this Mac | Downhill needs Apple silicon and macOS 14 or later. |
| The ride isn't smooth | Press **Command + 1** for Adaptive HD, and close other apps that use the graphics chip. |
| Less detail than before | On battery or in Low Power Mode the game lowers the detail until full power returns. |
| No sound | Press **M**. If that isn't it, pick an output in **System Settings > Sound** and restart the game. |
| Replays won't save | Allow Downhill to use Downloads in **System Settings > Privacy & Security > Files and Folders**. |
| The controller does nothing | Press one of its buttons. Prompts follow the device you last used. |

## Make a report

**Help > Make a Report** saves one file, `downhill-report-<date>.md`, in Downloads. It opens with a summary of what works and what doesn't, then the newest warnings, the last crash and a timeline. Nothing is sent anywhere: the file is yours to read and pass on.

If the game won't even open, this prints the same report in Terminal:

```sh
/Applications/Downhill.app/Contents/MacOS/Downhill --report
```

It leaves out your name, your Mac's name, folder names that hold your name, email and network addresses, and ID numbers.

## Debug mode

Without debug mode a report has warnings and the last crash, but no timeline. If a problem comes back:

1. Turn on **Help > Debug Mode**.
2. Play until it happens, then choose **Help > Mark This Moment**.
3. Choose **Help > Make a Report**.

Debug mode switches itself off after a week. The records are at most a few megabytes, in `~/Library/Logs/Downhill`, and are dropped after 30 days. **Help > Delete Records** removes them at once.
