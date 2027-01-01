# Under the hood

Downhill runs natively in Objective-C++ and Metal. The [board simulation](../src/Sim.h) runs at 120 Hz. It reads the same [snow surface](../src/Shared.metal) as the renderer, so the blue patch you see changes how far the board slides. [Audio](../src/SnowAudio.h) responds to edge pressure, speed and impact.

The [replay director](../src/Replay.h) keeps the last 12 seconds of rider poses, board tracks and spray, plus the best clip. That's how a run you rode from behind can play back from the side.
