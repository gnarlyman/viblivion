# Physics RC1 · movement and time in Viblivion

December 13, 2026 · [Fork](https://github.com/gnarlyman/viblivion) · [Synchronized base](https://github.com/gnarlyman/viblivion/commit/5a9f1a04a55175054060f31393f57e5cf2d162c3) · [Earlier experiment #12](https://github.com/gnarlyman/viblivion/pull/12)

## What a player should expect

RC1 keeps Havok. It changes when the game asks Havok, its actors, their animations and the camera to do work. The aim is to preserve the familiar 60 FPS game while making movement consistent at low frame rates and responsive at high ones. The practical test is to run next to a fast NPC while turning the camera. The player, the other character and the scenery should all move together without a second image appearing every other frame.

There is one gameplay schedule. It descends from the experiment called Mode 6. No number needs to be selected. An old `iPhysicsClockMode` entry has no effect and can be removed. The existing `[HAVOK] bPhysicsInterpolation` setting controls how rigid bodies are drawn between completed world steps. Leave it enabled for normal use. Switching it off does not change how often characters advance. The original engine's `iUpdateType` and `fMaxStepTime` no longer select the gameplay schedule in this build.

RC1 is a candidate for playtesting. A clean capture on a simulated clock does not establish zero input lag at the monitor, prove all save games safe, or guarantee perfectly smooth play. Keep the previous executable and use a separate save slot. The distribution contains engine files only. It requires an existing installation of the original 2006 game.

## Why this work started

Players saw several different problems after unlocking the frame rate. A jump could land at a different place, a stationary character could creep, the third-person body could seem doubled, and a nearby runner could vibrate while the whole scene still looked fluid. The first question was whether Havok disliked high FPS. The evidence implicated several callers as well.

* **World step** means advancing the rigid-body simulation, contacts and associated world work once. For example, a loose object rolling downhill belongs to this clock.
* **Actor update** means deciding what an active character is doing, advancing its animation, requesting movement and letting the character controller resolve that request against its surroundings. Movement can run even when no new rigid-body step is due.
* **Root motion** is the distance an animation asks the character to move. The game can use a rate derived from a clip or the displacement between two samples of the moving skeleton. Those paths differ during transitions.
* **Presentation** means the image actually drawn, including the camera, the visible character model and first-person hands. Even a mathematically correct collision position can look wrong when those pieces show different moments.

The 64-bit port, the Vulkan renderer and the unlocked clock changed together in the larger project. These experiments primarily varied timing on the same x64 renderer. They do not independently establish a fault in Vulkan, 64-bit arithmetic or Havok itself.

## Design principles

1. **Measure elapsed time.** An update count is a duration only at a particular frame rate. Convert gains, displacements and expiry decisions according to what the quantity represents.
2. **Give each event one owner.** A physical button transition belongs to the input poll that observed it. A collision step belongs to the world interval it advances. A player animation must not be advanced once in the cell list and again in the player update.
3. **Use present information.** Do not predict the next NPC position, delay an input until another full world step arrives, or hold back the camera to hide a stale actor. Existing interpolation of completed rigid-body transforms remains useful.
4. **Validate multiple layers.** Check raw input, actual simulation steps, requested animation motion, collision-resolved position, visible model, camera and pixels independently. An apparently good result at one layer can hide a failure at another.
5. **Preserve the reference deliberately.** Use Retail to establish behavior and use consistent input across frame rates to detect drift. When those goals disagree, document the choice and keep the control.

## The schedule

A divider of the current FPS would run world physics at 72 or 48 Hz at 144 FPS. It would also change when rendering speed changed. A duration accumulator lets the world keep its own cadence. The renderer and actors use the actual time available in this frame.

| Steady rendering rate | Typical world updates per frame | Actor updates in a gameplay frame |
| --- | --- | --- |
| 20 FPS | 3 | 3, each with one third of the elapsed time |
| 24 FPS | 2 and 3 alternating | 2 or 3, elapsed time divided equally within that frame |
| 30 FPS | 2 | 2 |
| 60 FPS | 1 | 1 |
| 120 FPS | 0 and 1 alternating | 1 every frame |
| 144 FPS | 60 of 144 frames advance the world at steady state | 1 every frame |
| 240 FPS | 60 of 240 frames advance the world at steady state | 1 every frame |

The starting phase can shift the order. A 120 FPS picture with no world tick is still a new rendering of newly updated characters. The earlier vibration was possible even when **no complete image was duplicated**.

### A frame in detail

The implementation lives primarily in [Main.cpp](../src/Oblivion/Misc/Main.cpp), [bhkWorld.cpp](../src/BSHavok/bhkWorld.cpp) and [TES.cpp](../src/TESShared/TES.cpp).

1. On the SDL path, wait for the software frame cap before polling input. Sleeping after polling would age that input. The operating system, GPU queue and monitor can still add delay.
2. Add nonnegative elapsed time to a double-precision remainder. Count whole 1/60-second intervals with a one-millisecond tolerance for a 16, 17, 17 ms timer. An early tick leaves a signed debt to repay. Clamp the displayed interpolation fraction at zero when this happens.
3. Limit catch-up to six world steps and retain at most one more step of debt. This deliberately sheds excess world time after a severe stall. Normal 20–240 FPS results cannot be extrapolated to long freezes or sustained single-digit FPS.
4. Keep frame-level work such as scripts, calendar and menu processing on its existing frame path. In active gameplay take at least one actor pass. When several world steps are due, divide the measured frame time across their passes. Process active characters and their animations on that interval.
5. For each due world step, restore the fixed interval for the associated cell, effect and projectile updates. When none is due, refresh the physics scene nodes without stepping the world. Restore the outer frame duration before presentation.
6. Reset accrued world time across menu and loading boundaries. The upstream `@repro` reset clears the new fractional clock too. A stale fraction from a previous scene can otherwise move an input to the opposite side of a tick boundary.

This is a single-thread timing policy. It creates no independent simulation worker. The x64 game uses the new path automatically. The original non-port source path remains behind the project's existing compile guards.


## How the pieces fit together

### Input and movement

[controls.cpp](../src/Oblivion/Misc/controls.cpp) distinguishes holding a button from pressing or releasing one. During a long frame the first actor pass sees the edge. Later passes can still see a held direction. The input helper restores temporary bindings used by auto-move and analog movement between passes. Scrolling and clicks must not be multiplied by the number of steps.

Mouse motion is a displacement measured since the previous poll. At 20 FPS, 36 horizontal counts in a frame with three actor updates become 12 counts per update. A single count becomes three fractional contributions. Applying all 36 counts in the first pass gives the right final angle but sends the character down a different path. Applying 36 on every pass triples the turn. The selected calculation divides before sensitivity and consumes the measured input within the same rendered frame.

A stick is a rate. [PlayerCharacter.cpp](../src/Oblivion/AI/PlayerCharacter.cpp) integrates its acceleration curve over the elapsed interval, including any portion after the ramp reaches full speed. With the tested input of 63, a sensitivity of 0.03 radians per unit per second and the default half-speed start over 0.4 seconds, a 0.6 second hold should turn about 54.145 degrees. Reversing without passing through neutral is a separate check. The controller tests establish agreement with the Viblivion curve. The Retail keyboard timeline cannot prove original controller parity.

### Animation ownership and stopping

[TESObjectCELL.cpp](../src/TESShared/TESObjectCELL.cpp) leaves the active player and a directly driven mount out of the general animation pass. The player path chooses movement flags and animation before consuming the displacement. Ordinary AI, special player states and riding need distinct ownership. Advancing the rider or horse twice, or waiting one frame to select its gait, changes the very first movement step. Starting a sequence at its current time establishes its initial transform without inventing a future sample.

[Animation.cpp](../src/TESShared/Animation.cpp), [NiControllerSequence.cpp](../src/Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.cpp) and [NiBlendAccumTransformInterpolator.cpp](../src/Gamebryo2.0/CORELIBS/NiAnimation/NiBlendAccumTransformInterpolator.cpp) address several independent sources of lost motion.

* A newly activated clip may initially have zero weight. Record its starting transform so the first weighted interval has a real displacement.
* When two clips become one, anchor the surviving transform to the last blended result. A reset here could throw away an entire interval and look like a brief stop.
* During a gait fade, advance playback phase at the movement rate when the animation supplies the displacement. The direct rate-based movement path already accounts for speed. Applying it again would double-count it.
* Keep a small time remainder between updates of the single-precision animation clock on Windows x64. Align the lower-body sequence start with the clock value actually handed to the sequence manager. Preserve the existing object layout checks.
* A 60 Hz end-of-step weight and a much shorter end-of-step weight do not sample the same portion of a blend. The moving root gets a positive half-step timing adjustment for short intervals. This does not move the entire rendered skeleton ahead in time.

[Actor.cpp](../src/Oblivion/AI/Actor.cpp) and [HighProcess.cpp](../src/Oblivion/AI/HighProcess.cpp) handle the turn-to-idle decision. With the tested 100 ms minimum, Retail charges time on the last held pass and on the pass that selects idle. Four intervening 60 Hz intervals remain, about 66.67 ms. The player uses elapsed time and the nearest available simulation boundary. A 144 FPS run can change at 69.44 ms. Choosing the nearest pass still leaves quantization. A second call to the entire player update at expiry could fire unrelated gameplay actions twice.

First and third person can still coast different distances. The sampled hand-to-hand turn had a first-person blend value of nine and zero for the corresponding third-person clip. Compare like views, stance, held duration and animation phase before interpreting the effect of a code change.

### Collision, gravity and water

[bhkCharacterController.cpp](../src/BSHavok/bhkCharacterController.cpp) receives displacement and resolves it against contacts. An animation requesting forward travel and an actor moving backward can both be accurate measurements when a different path touches a curb.

* **Starting and stopping.** A floor on displacement per update becomes a higher minimum speed as FPS rises. Scale the rest tolerance with the actual interval. A velocity modifier intended for a short contact should not leak into the following step when the current step lasts less than 10 ms.
* **Ground and air.** A nearby supporting surface is not necessarily a landing. Preserve downward motion while unsupported. Consume a permitted takeoff before ground acceleration is applied again and select the jump loop even when the next animation sample is already airborne. [Ground steering](../src/BSHavok/bhkCharacterStateOnGround.cpp) reconstructs the normal velocity each pass, so contact bias needs a consistent speed. Existing time-aware air steering remains in place.
* **Water.** [Swimming](../src/BSHavok/bhkCharacterStateSwimming.cpp) limits an upward stroke as it crosses the float line. Otherwise an overshoot followed by a correction can look like bobbing. A submerged jump and the request to swim again can straddle one update. Divide that update at the transition, account for gravity and retained movement, then restore the full step metadata. Preserve a pending swim request across the split. Test moving and stationary re-entry separately.

These corrections are tied to the units and state transitions at the call sites. They do not change the global gravitational constant to tune one jump.

### Camera and presentation

Look input, rendered body, first-person arms, mount and camera should describe the same completed movement. The earliest player-only fixes moved one visible element without its neighbors. That improved one view while destabilizing the other. RC1 removes the earlier extra player drawing offsets. The follow camera accounts for movement of its target over the elapsed interval. Manual third-person free look keeps a relative heading and tilt and returns on an arc. Camera collision can still shorten that arc. Releasing free look applies the current input to gameplay immediately.

First person changes viewpoint when leaving free look. Both original and candidate captures show that switch between consecutive pictures. A camera cut fails a literal continuous-view test even when intentional. The original also discarded a mouse sample on that transition. RC1 preserves it. This can change the final heading and walking position relative to Retail.

### What this does not change

There is no replacement solver, generated frame, network-style extrapolation, speculative NPC movement, monitor-specific divider, or extra queued player pose. The upstream repro tools, Vulkan renderer, existing display controls and game assets remain available. Prior QA traces, virtual devices and Motion Lab code stay outside the game source. The upstream summon shutdown fix proposed in [#112](https://github.com/new-coke/viblivion/pull/112) was outside the synchronized base. The corresponding G-53 shutdown failure remains a separate investigation.


## Experiment history and decisions

The names below identify historical builds and QA logs. They are not settings in this release. The original clock experiments started with [ca01201](https://github.com/gnarlyman/viblivion/commit/ca01201ec78ebaccdd53df3537b9cc0c4e9c530e). [e434bc5](https://github.com/gnarlyman/viblivion/commit/e434bc53cd2529f7f80fd6a5ec0023514ebefd58) added the direct actor schedule. The later changes were tested as local builds on top of it.

| Experiment | Behavior | What we learned |
| --- | --- | --- |
| A, existing schedule | Frame-rate player with existing corrections | Good response was possible while long jumps and contacts still varied. World traces already counted 60 steps per second in the reference setup. |
| B, corrections disabled | Kept timing, removed selected jump, air, slope and trap corrections | Low-FPS jumps got worse. Removing every correction before measuring would have thrown away useful behavior. |
| C and D, unified | Player and actors shared world ticks, with and without those corrections | Long jumps and drops stabilized. Input edges needed buffering and movement could wait for a tick. Drawing poses between prior ticks cost visible response. |
| E, hybrid | Player every frame, other actors on world ticks | Fast response, better contact in some cases. Landing, slope and relative motion issues remained. |
| F, resampled, historically Mode 5 | Reconciled player samples with world ticks and adjusted rendered poses | Strong jump accuracy. First-person hands, chase camera and NPCs exposed mismatched sample times. A correction for one view could regress the other. |
| Direct actors, historically Mode 6 | Advance active characters and their animations with the current frame, subdivide long frames, retain fixed world timing | Best combined evidence for immediate input, moving NPCs and a consistent camera. Chosen for RC1. |

### Why the design changed

**Jump accuracy was insufficient as the only gate.** In the initial hybrid comparison, Retail jump travel was 60.226 game units. F measured 60.222, 60.221, 60.302 and 60.222 at 30, 60, 144 and 240 FPS. Yet four short taps traveled just 61.292 at 240 FPS against 70.280 in Retail. In the same experiment, C/D took about 27.08 ms to show forward motion at 240 FPS, versus 4.17 ms for E/F. Those are script-to-observation intervals in that test, not measurements from a physical input device to the display.

**A smooth camera can expose an uneven NPC.** In the first-person Market District overtake at 120 FPS, the earlier mode held the runner's position on 72 of 143 intervals. The direct actor trial held on zero. Relative progress reversed on 34 of 67 visible faster intervals before and zero of 69 after. Neither recording had a duplicated full image. These were V#1049 and V#1158, with Hassiri running past a moving Breton. The reported player was an Imperial. Actor identity, mode and camera matter when reproducing the observation.

**A frame-time graph cannot tell us which part moved.** Browser buffering made smooth captures look jerky until the frames were decoded. Replaying a frame while moving the playback cursor could also create a false impression of a simulator stall. Inspect frame labels, raw screenshots and position traces before attributing playback problems to the game.

**Always compare the actual motion request.** In the 240 FPS mounted startup trial, V#1701 and V#1708 both sampled initial animation displacement 0.0048599. The first measured horizontal move changed from zero to 0.0044 after the rest threshold fix. A motion trace at the animation alone would have missed the loss. The five mounted controls in V#1707–1710 and V#1713 began moving immediately. Those experiments cover walk, faster movement, steering, jumping and dismounting under specific conditions.

**Water has more than one boundary.** In V#1391–1430, ten ascents at five rates in both views ended at the tested float height of −102.4 without a vertical reversal. That did not settle the separate jump and re-entry transitions. The later work divided an interval at those boundaries. Repeat checks after an update to water height, gravity, collision or character animation.

**Don't average away a single bad image.** In the 20 FPS keyboard-and-mouse run V#2438, a turn put the player near a curb and three steps went backward during release. The prior quarter-second recording ended too early. Extending capture to half a second exposed the problem. Distributing the mouse displacement across the current passes kept the turn on its intended route in V#2439. An ordinary build without diagnostics also matched all 35 sampled states on each of four 20 FPS routes. A correct route in this fixture is not a general curb fix.

### Designs left out

* Predicting a future actor pose can cause corrections after a collision or change of direction. It was ruled out. A second buffered player pose also conflicts with the response goal.
* Moving only the camera, or translating only the visible player, can separate the view from the hands, rider, mount, collision and script-visible position. The separate resampling and render offsets are gone.
* Additional camera clearance probes reduced some post-obstruction snaps but induced visible zoom on reversal in the WarehouseLock cases. The trial was backed out. Keep both straight approaches and reversals in future camera testing.
* Build 116 added a leading actor-only pass on some long frames. At 24 FPS the controller coast became identical across two start phases, 13.596 units instead of 12.915 and 13.517. But the mouse turn ended 2.01 units from the 60 FPS path instead of 0.37. Extra actor work and a worse route made this a poor default.
* Build 117 integrated displacement around the measured turn using a midpoint and chord length. It compiled. A calculation on existing paths suggested smaller differences across rates, but it also shifted the 60 FPS path by roughly 10.7 units on a one-second mouse turn. It was never validated in gameplay and is excluded.
* Build 115 is the selected behavioral baseline. The release removes mode selection and dormant experimental code, porting the retained changes onto the newer upstream base. A binary built from an earlier experimental branch is not RC1.


## How to interpret the tests

The research took place on Windows x64 using the [Viblivion QA harness](https://github.com/gnarlyman/viblivion-qa). R# identifies a Retail capture and V# identifies a Viblivion capture in the local research database. The numbers are useful for finding the original traces. They are not GitHub issue numbers. The historical experiments used additional local Motion Lab tools and diagnostic builds. Downloading this game branch alone does not recreate that database.

There are three different comparisons.

1. **Matched Retail.** Run the same scenario with the same key and mouse schedule in both engines. Check the input logs, initial position, cell, stance, camera and time of day before comparing trajectories. A full-scene comparison also sees unrelated state, lighting, NPCs and different draw distances.
2. **Cross-rate motion.** Hold an input for a known elapsed time in Viblivion. Use a 60 FPS Viblivion control at actual shared timestamps. R#321 supplies a load and weather timeline for the custom motion tests. It has different movement commands. Generic failures against that placeholder are not comparisons of the same action.
3. **Production check.** Use the packaged executable with a test harness in an isolated profile. Compare the player state presented each frame with the trace build for the same route. This catches errors in extracting the final code or in the instrumentation itself.

A screenshot and an average FPS counter cannot establish continuous movement. For a release test, include frames before input and at least half a second after release. Check that every expected frame exists, has the right timestamp and shows the intended scene. Compare moving pixels, model and camera coordinates separately. Track an NPC relative to a moving player. Count holds and direction reversals only while that target is actually visible and moving in the tested direction. Unexpected repeated frames during constant movement are failures. A still camera, a deliberate pause, an animation pose or a view switch needs its own expectation.

### Avoid these measurement errors

* A 1.2 second command is 28.8 frames at 24 FPS. Rounding its endpoints changes which part of the animation is sampled when the key comes up. The one-second controls eliminate that ambiguity for integer FPS. Compare exact shared samples, including the starting and final position. At 24 and 60 FPS that yields 13 samples including the endpoints.
* Shifting a script by two source frames can round to the same displayed frame. Verify the first executed tick count in the trace. At 24 FPS the three-source-frame shift exercised the opposite phase. At 40 FPS the two-frame shift was sufficient.
* Check when movement actually starts. A character that responds immediately can finish its last moving step before another character starts braking. Report raw release travel as well as the distance after the same number of moving intervals.
* A sharp change of direction can be input, contact, a controller threshold or a camera collision. Reproduce the same turn in the open and near walls. Measure the requested root motion before changing gravity or collision response.
* Trace builds can change timing. Repeat the decision cases with the ordinary executable, compare recorded inputs and transforms, and keep the per-build recordings separate. A noisy aggregate score alone is insufficient to judge a small change.
* Scripted time does not measure wall-clock frame pacing. Real VSync, a software limiter, a threaded renderer, a browser decoding queue and physical monitor response are separate tests.

### What remains frame-rate dependent

On the selected pre-release build, the third-person running turn ended 5.38 game units away from the 60 FPS route at 120 FPS and 6.31 away at 144 FPS after one second. These are endpoint distances, not percentages of speed or counts of stutters. The camera can reach the intended angle while the character follows a slightly different curve. Moving the entire current displacement using the ending heading is a likely contributor. The difference may become visible near an obstacle. Do not move a test fixture just to avoid that obstacle.

The third-person controller coast in the same one-second series measured 13.771 units at 60 FPS and 13.818 at 144 FPS. The two 24 FPS phases measured 12.915 and 13.517. This effect involves the timing of the animation blend and the sampled part of the authored gait. The measured requested root motion tracked actual travel closely on flat ground. Changing the Havok solver alone is unlikely to remove the difference.

## RC1 verification record

Windows x64 release source [3788da0](https://github.com/gnarlyman/viblivion/commit/3788da02a933794970eba3ce0aa326aeb8e74eb7) on the synchronized fork. The local build registry assigned **118**. The archive was unpacked and the executable compared byte for byte with the linked output. No QA instrumentation was compiled into the release. Its SHA-256 is `88e314916fbb22baaf87df0384e170f526415cc7f4338d14c65556f3f5c0c020`.

The captures used headless Vulkan, HDR on, bloom off, MSAA off, rigid-body interpolation on and no experimental clock setting. The older Motion Lab verifier expected the removed setting. For RC1 the check instead verified the registered executable against the archive, absence of the setting from the executable and overrides, clean exit, requested captures and the renderer log. The numeric suffix in historical scenario names identifies the test fixture.

### Extraction check against build 115

Each rate has six one-second routes covering first and third person with mouse running turns, controller running turns and controller walking arcs. Recorded inputs matched. Positions and rotations include the pre-input state, one second held and half a second neutral. The maximum position difference below is the largest absolute change in one component. This compares the same rate across builds.

| FPS | Baseline runs | RC1 runs for the six routes | States per route | Largest position difference | Largest rotation difference |
| --- | --- | --- | --- | --- | --- |
| 24 | V#2469–2474 | V#2529, 2530, 2532–2535 | 37 | 0.000977 units | 0.000001 radians |
| 120 | V#2493–2498 | V#2537, 2538, 2541–2544 | 181 | 0 | 0 |
| 144 | V#2481–2486 | V#2553–2558 | 217 | 0 | 0 |

Market overtake runs in both views were V#2531 and 2536 at 24 FPS and V#2539 and 2540 at 120 FPS. In the 120 FPS captures the runner is visible alongside the moving player at frame 4898. These release images establish the scene and full-frame motion. The historical individual NPC hold counts came from the earlier diagnostic runs.

### Consecutive capture check

The release completed 38 headless runs and exited cleanly in each. The 30 custom routes at 24, 120, 144 and 240 FPS recorded 6,490 images including the lead-in and release. All 4,088 image pairs in the active input windows had measurable screen motion and zero pairs had identical full-frame luminance. The 240 FPS runs V#2559 through V#2566 include a mounted jump and a first-person Market District overtake. This is a screen-level integrity check. It cannot rule out uneven spacing, a held limb or NPC pose within an otherwise changing frame, or delayed presentation on a physical monitor.

The eight remaining runs are the paired tests below. The 38-run sample is a release check. Broader historical measurements throughout this document describe their respective experimental builds. A new full sweep against unmodified upstream main was not part of this release check.

### Matched 60 FPS Retail controls

Each pair recorded 28 requested screenshots per engine. Three overall comparisons were partial matches and five diverged. No pair proved full parity. The harness reported no failed hard gates. A clean exit or good player endpoint does not override the comparison result.

| QA scenario | Retail | RC1 | Overall verdict |
| --- | --- | --- | --- |
| `s_edge_control_pov_stop_turn_retail` | R#2259 | V#2546 | Partial match |
| `s_edge_control_stop_turn_retail` | R#2263 | V#2548 | Diverged |
| `s_edge_control_pov_orbit_exit_walk_retail` | R#2465 | V#2547 | Diverged |
| `s_edge_control_gait_retail` | R#1752 | V#2552 | Diverged |
| `s_mount_control_walk_retail` | R#1616 | V#2550 | Diverged |
| `s_mount_control_jump_retail` | R#1613 | V#2545 | Diverged |
| `s_swim_control_level_retail` | R#1323 | V#2549 | Partial match |
| `s_swim_control_level_jump_retail` | R#1488 | V#2551 | Partial match |

In the two running-turn controls Retail remained at the start on the first recorded interval. RC1 moved immediately. After release Retail traveled 51.353 units in first person and 26.870 in third. RC1 traveled 35.746 and 11.626. After aligning 72 moving steps, the respective Retail distances were 35.793 and 11.690. The endpoints differed by 0.386 and 0.322 units. This explains much of the raw difference on this route. It does not explain every scene difference in the table.


## Playtest checklist

Use the original game with the Windows x64 archive. Extract beside the original executable and the Data folder. Start `Oblivion64.exe`. The first run can spend time compiling shaders. Warm the scene before judging repeating movement. Keep the previous distribution together for rollback. No new save or INI setting is required.

Use the same save, location, weather, movement speed, equipment and view when comparing builds. Record FPS, refresh rate, VSync, limiter, input device, camera mode, actor race, location, action and whether the effect persists at rest. A short clip with a few seconds before the event is more useful than a single screenshot.

| Area | Exercise | What to look for |
| --- | --- | --- |
| First person | Walk, run, strafe, turn slowly, reverse direction, look up and down, switch between drawn and lowered hands | Hands sliding relative to the camera, a held image, a delayed first turn |
| Third person | Repeat the same actions, orbit while moving, release free look during a turn, approach a column then reverse | Body vibration, alternating chase distance, obstruction snaps, sudden zoom |
| NPCs and contacts | Run through the Imperial City Market District beside a faster NPC, let them overtake, then repeat standing still | The runner stepping forward and back against a steadily moving street, contact drift |
| Ground and air | Short taps, eight directions, crouch, auto-run, change gait, stairs, slopes, curbs, jump from a standstill and while moving, descend a ledge | Missed input, backward settling, a floating landing, a skipped takeoff |
| Water | Enter from the bank, float, dive, ascend through the surface, jump while still and while turning, exit onto land | Bobbing, sinking, repeated takeoff, a lost return to swimming |
| Riding | Mount, start, walk, gallop, steer, change gait, jump and dismount | A missing first step, rider and horse moving out of phase, camera discontinuity |
| World and lifecycle | Watch loose objects and a ragdoll while moving, open and close menus, reload, cross an exterior cell, enter an interior, quit | Objects pulsing at the display rate, stale catch-up after a pause, crash or hang |
| Analog input | Slow partial tilt, stick reversal, cross the walk/run threshold, hold a diagonal, switch between mouse and controller | Incorrect response curve, duplicate transitions, drift on release |

Start with a locked 120 FPS session on a 120 Hz display. Repeat the same route at 60 FPS and a low stable rate. Include 24 or 40 FPS to exercise changing numbers of world steps. Then try 144 or 240 FPS and a variable-rate session. Alter one variable at a time. Warm-up stutter, a missed presentation deadline, repeated character poses and a deliberate camera switch have different causes.

## Priorities after RC1

1. **Measure real delivery.** Capture physical input and monitor response with a high-speed camera or equivalent latency equipment. Correlate polling, CPU submission, GPU completion and actual presentation. Test FIFO VSync, a frame cap and uncapped rendering with stable and fluctuating GPU load. Headless images cannot prove this.
2. **Retest near geometry.** Reproduce the camera obstruction and reversal issues with a clear line-of-sight control. Check doorways, rails, corners, slopes and very fast NPC contacts. Preserve the precise approach, because small route changes can select different collision surfaces.
3. **Reduce cross-rate drift without changing the reference silently.** Compare the actual requested, resolved and displayed paths. Keep the 60 FPS trajectory as a control. Check several start phases and the whole turn, including the first frame. A better endpoint can hide a mid-turn deviation.
4. **Expand compatibility coverage.** Test different skeletons, player races, first-person animations, encumbrance, custom movement speeds, multiple AI actors, scripted control, abilities, save/load and long sessions. Verify unusual input mappings, controllers and simultaneous inputs. Repeat the older low-rate, mounted, water and uneven-clock matrix on the exact binary before recommending it as a default.
5. **Review integration and performance.** Active actors may run more frequently than the old tick-based prototypes. Profile crowded scenes and CPU-limited areas. Check whether any callback assumes a fixed rate. Exercise long stalls, pause transitions and the catch-up limit. Review the global animation changes with modded clips and non-player skeletons.
6. **Verify other targets independently.** The tested package is Windows x64. Other platforms, the original 32-bit matching build and alternative backends have not been validated here. The precision and gait fields guarded by `_WIN64` need explicit layout and behavior checks before extrapolating.

## Rebuilding and maintaining the evidence

The source commit is separate from this documentation. On a prepared Windows checkout, follow the repository build prerequisites for MSVC, SDL, OpenAL and FFmpeg. Run `python -I toolchain/build_x64.py --link` using the project's configured interpreter. Package the resulting `build/x64/Oblivion.exe` with `toolchain/tools/package_release.py windows-x64 physics-rc1` and the Windows runtime extras listed in the [release workflow](../.github/workflows/release.yml). The packaged game executable is named `Oblivion64.exe`. Keep debug symbols separately. Do not distribute a QA proxy, a diagnostic overlay, the original game's data files or a personal profile.

For future investigations save the source SHA, binary hash, manifest, effective settings, input log, player states, frame numbers, screenshots and comparison report together. For traced experiments also retain the per-pass durations, executed world count, support normals, requested displacement, clip name, blend weights and camera transform. The local research profile is named `unified_20261213`. Key records include `physics-clock-results-20261213.md`, `hybrid-clock-results-20261213.md`, `motion-lab-20261213.md` and the companion camera, controller, stopping and release notes in the QA research directory. These are historical working records. This document contains the decision, failure cases and release measurements needed without access to those local files.
