# Physics RC1 · movement and time in Viblivion

December 13, 2026 · [Fork](https://github.com/gnarlyman/viblivion) · [Synchronized base](https://github.com/gnarlyman/viblivion/commit/5a9f1a04a55175054060f31393f57e5cf2d162c3) · [Earlier experiment #12](https://github.com/gnarlyman/viblivion/pull/12)

## What a player should expect

RC1 keeps Havok. It changes when the game asks Havok, its actors, their animations and the camera to do work. The aim is to preserve the familiar 60 FPS game while making movement consistent at low frame rates and responsive at high ones. The practical test is to run next to a fast NPC while turning the camera. The player, the other character and the scenery should all move together without a second image appearing every other frame.

There is one gameplay schedule. It descends from the experiment called Mode 6 and is extended here with per-frame/per-pass clock decoupling, sub-60 FPS actor pass subdivision, circular-arc turn compensation, camera/mount synchronization, and Havok character/ragdoll parity fixes. No mode number needs to be selected. An old `iPhysicsClockMode` entry has no effect and can be removed. The existing `[HAVOK] bPhysicsInterpolation` setting controls how rigid bodies are drawn between completed world steps. Leave it enabled for normal use. Switching it off does not change how often characters advance. The original engine's `iUpdateType` and `fMaxStepTime` no longer select the gameplay schedule in this build, though `[HAVOK] fMaxTime` still sets the Havok fixed solver step (`QFixedStep()`) separately from the `1/60 s` reference frame quantum (`QReferenceStep()`).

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
| 30 FPS | 2 | 2 (subdivided up to `minActorPasses <= 6`) |
| 60 FPS | 1 | 1 |
| 120 FPS | 0 and 1 alternating | 1 every frame |
| 144 FPS | 60 of 144 frames advance the world at steady state | 1 every frame |
| 240 FPS | 60 of 240 frames advance the world at steady state | 1 every frame |

The starting phase can shift the order. A 120 FPS picture with no world tick is still a new rendering of newly updated characters. The earlier vibration was possible even when **no complete image was duplicated**.

### A frame in detail

The implementation lives primarily in [Main.cpp](../src/Oblivion/Misc/Main.cpp), [bhkWorld.cpp](../src/BSHavok/bhkWorld.cpp) and [TES.cpp](../src/TESShared/TES.cpp).

1. On the SDL path, wait for the software frame cap before polling input. Sleeping after polling would age that input. The operating system, GPU queue and monitor can still add delay.
2. Add nonnegative elapsed time to a double-precision remainder (`PauseClock()` preserves world time cleanly across menu/console pauses while keeping dialog/`FADER_TO_BLACK` advancing and resetting on loads). Count whole fixed steps with a two-millisecond early-tick tolerance (`s_substepTol = 0.002`) so minor jitter does not miss a 60 Hz step. An early tick leaves a signed debt to repay, and the displayed interpolation fraction clamps to zero when debt is active.
3. Scale catch-up step limits cleanly (`maxSteps >= 6`) and retain at most one more step of debt, shedding excess wall time after severe stalls. Keep frame-rate independent sub-60 FPS actor pass subdivision (`minActorPasses <= 6`) so low frame rates do not take single giant movement or Havok steps.
4. Keep once-per-frame systems (`BSTreeManager::Update(frameSeconds)`, `TES::UpdateCurrentGridCell`, and outer frame `g_timePassed`) decoupled from Havok step boundaries, and move AI/pathing/door budget updates into `ProcessLists::UpdateProcessListsFrame(frameSeconds)` so sub-50 FPS runs do not lose door or pathing progress. Update `UpdateTempEffects`, `UpdateCellAnimations`, and `MagicProjectile::Update` on each gameplay pass with the pass interval, and guard `ForceUserAction` to the `< 8` keybinding range at all frame rates.
5. For each due world step, advance Havok cleanly at `QFixedStep()` while preserving reference constants (`QReferenceStep()` = `1/60 s`). When none is due, refresh physics scene nodes only on the actor pass without forcing extra whole-scene traversal (`GridCell` outer-ring skip is also bypassed so physics nodes never go stale). Restore the outer frame duration before presentation, and reset accrued world time across menu and loading boundaries.
6. Integrate upstream stability fixes (`PR #101` `Main::QFrameCount()` frustum cache invalidation and `BSFaceGenNiNode` dt normalization, `PR #99` `bhkBlendController` `DoKnockDown` & unconditional `1 / QFixedStep()`, `PR #92` landing Z-velocity / `fHighFpsLandingTime` / contact push / knockback protection / projectile `bStateOnly` Frame-1 gravity shift, plus `groundTakeoff` `setLinearVelocity` sync and `Actor::DoTrap` `bUseHavokTrapStep`).

This is a single-thread timing policy. It creates no independent simulation worker. The x64 game uses the new path automatically behind portable `#ifdef VIBLIVION` compile guards (`sizeof(void*) != 8 || offsetof(...) == 8`). The original non-port source path remains untouched.


## How the pieces fit together

### Input and movement

[controls.cpp](../src/Oblivion/Misc/controls.cpp) distinguishes holding a button from pressing or releasing one. During a long frame the first actor pass sees the edge. Later passes can still see a held direction. The input helper restores temporary bindings used by auto-move and analog movement between passes. Scrolling and clicks must not be multiplied by the number of steps.

Mouse motion is a displacement measured since the previous poll. At 20 FPS, 36 horizontal counts in a frame with three actor updates become 12 counts per update. A single count becomes three fractional contributions. Applying all 36 counts in the first pass gives the right final angle but sends the character down a different path. Applying 36 on every pass triples the turn. The selected calculation divides before sensitivity and consumes the measured input within the same rendered frame.

A stick is a rate. [PlayerCharacter.cpp](../src/Oblivion/AI/PlayerCharacter.cpp) integrates its acceleration curve over the elapsed interval, including any portion after the ramp reaches full speed. With the tested input of 63, a sensitivity of 0.03 radians per unit per second and the default half-speed start over 0.4 seconds, a 0.6 second hold should turn about 54.145 degrees. Reversing without passing through neutral is a separate check. The controller tests establish agreement with the Viblivion curve. The Retail keyboard timeline cannot prove original controller parity.

### Animation ownership and stopping

[TESObjectCELL.cpp](../src/TESShared/TESObjectCELL.cpp) leaves the active player and a directly driven mount out of the general animation pass. The player path chooses movement flags and animation before consuming the displacement. Ordinary AI, special player states and riding need distinct ownership. Advancing the rider or horse twice, or waiting one frame to select its gait, changes the very first movement step. Starting a sequence at its current time establishes its initial transform without inventing a future sample.

[Animation.cpp](../src/TESShared/Animation.cpp), [NiControllerSequence.cpp](../src/Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.cpp), [NiBlendAccumTransformInterpolator.cpp](../src/Gamebryo2.0/CORELIBS/NiAnimation/NiBlendAccumTransformInterpolator.cpp), [HighProcess.cpp](../src/Oblivion/AI/HighProcess.cpp), and [PlayerCharacter.cpp](../src/Oblivion/AI/PlayerCharacter.cpp) address independent sources of lost motion and turn/camera/mount divergence:

* **60 Hz-anchored circular-arc turn compensation (`HighProcess::MoveThroughTurn` / `MoveWithTurn`):** Moving a sub-step displacement along the end-of-step heading bends high-FPS turns inward (`5.38–6.31 u` on RC1). Computing `shift` and `scale = sinc(halfDelta) / sinc(halfStep)` anchored to `QReferenceStep()` preserves 60 FPS behavior (`shift = 0`, `scale = 1`) while collapsing 20–240 FPS + jitter turn drift down to `<= 0.115 u` (`0.0000–0.0719 u` in 1P).
* **Analytical chase camera (`PlayerCharacter::ChaseTarget`):** Replaced frame-dependent chase camera stepping around `UpdateCamera(0)` with an analytical filter (`ResetChaseCameraState()` in ctor/`LoadGame`/`PositionPlayer`), improving 1P/3P Retail control parity (`pov_stop_turn_retail` visual score `82.26% -> 84.69%`) and keeping 3P chase trajectories within `<= 0.1126 u` across `20–240 FPS + jitter`.
* **Mount & animation sync (`mountSampled` / `SyncTimeFrom` / `CopyMembers`):** Keeps mounted player/horse animations lock-stepped (`0.0 u` rider/horse XY error across 60–240 FPS) and preserves `m_fGaitRate` across `NiControllerSequence::CopyMembers`.
* **Blend & phase continuity:** Records initial transforms for zero-weight newly activated clips, anchors surviving transforms on 2->1 transitions, scales blend phase cleanly during gait fades without double-counting, and retains single-precision x64 time remainders under portable layout assertions.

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

### Remaining cross-rate differences after the post-RC1 overhaul

Circular-arc turn compensation (`HighProcess::MoveThroughTurn` / `MoveWithTurn`), `ChaseTarget` analytical smoothing, `mountSampled` / `SyncTimeFrom`, and sub-60 FPS `minActorPasses` subdivision reduced the previously measured `5.38–6.31 u` one-second turn drift down to `<= 0.115 u` (`0.0000–0.0719 u` in 1P `flat_turn_6`) across `20–240 FPS` and `80,240` / `90,180` jitter schedules, with `0` directional lag frames across eight-way strafes and reversals (`<= 0.15 u` over `1228 u`). Remaining observed differences are bounded and scenario-specific:

* **Open-route 24 FPS / 40 FPS 3P turn phase (`0.26–0.46 u`):** At integer-divisor sub-60 FPS schedules on `s_motion_tp_1s_flat_turn_6`, discrete step boundary quantization and `ChaseTarget` lag leave `0.4621 u` at 24 FPS and `0.2642 u` at 40 FPS (while `120/144/240 FPS` and jitter remain within `0.0179–0.0982 u`).
* **Long-distance mounted swimming (`s_water_swim_horse`):** Across a ~193,000-unit traverse, `120/144/240 FPS` agree within `~3.4 u` of each other (`Y = -27057..-27060`), offset by `~27 u` from `60 FPS` (`Y = -27031.7`).
* **Obstacle-deflected strafe (`s_strafe`):** In Weye, holding right strafe across 160 frames interacts with nearby static/NPC geometry (`15.68 u` at `240 FPS`), whereas obstacle-free eight-direction strafes/reversals match within `0.016 u`.

## RC1 verification record (historical baseline, commit `3788da0`, Build 118)

Windows x64 release source [3788da0](https://github.com/gnarlyman/viblivion/commit/3788da02a933794970eba3ce0aa326aeb8e74eb7) on the synchronized fork (`Oblivion64.exe` SHA-256 `88e314916fbb22baaf87df0384e170f526415cc7f4338d14c65556f3f5c0c020`) established baseline extraction parity against Build 115, zero frozen full-frame pairs across 38 runs, and `0.322–0.386 u` aligned retail endpoint proximity on turning routes after shifting the initial response window.

## Post-RC1 overhaul verification record (physics-rc2, Builds 119 / 120 / 134)

Clean Windows x64 release binary (`Oblivion64.exe` SHA-256 `52a6f8b50cdde1b28561be1f5553a8f727d410bc982bd4ba33d0f93df4d5f47b`, registered as Build `119` in the Motion Lab probe DB and Build `134` in `vibqa`), verified uninstrumented against the Motion Lab traced Build `120` at 240 FPS (`tp_1s_flat_turn_6` optical flow identical to 6 decimals: `0.041653 px` mean / `0.031738 px` median / `0.149742 px` peak; `fp` within `0.003 px`: `0.036377` vs `0.037180 px`).

### Motion Lab sweep (`20–240 FPS` + jitter, Build 120, `--no-retail-clock`)

| Route / Check | Rates tested | Result summary | Key measurement vs 60 FPS |
| --- | --- | --- | --- |
| `analyze.py` state/trace batch (`V#2575–2654`) | `20, 24, 30, 40, 60, 120, 144, 240` + `80,240` / `90,180` jitter | `80/80` exit `0` | Clean trace/motion capture across all 10 timelines |
| `s_motion_fp_1s_flat_turn_6` | All 10 timelines | Pass | Max `d60 = 0.0719 u` (`0.0000` at `20/60`, `0.0353` at `120`, `0.0647` at `144`, `0.0401` at `240`) |
| `s_motion_fp_1s_pad_arc_6` | All 10 timelines | Pass | Max `d60 = 0.1097 u` (`0.0000` at `20/30`, `0.0397` at `120`, `0.0542` at `144`, `0.0391` at `240`) |
| `s_motion_tp_1s_pad_arc_6` | All 10 timelines | Pass | Max `d60 = 0.1153 u` (`0.0274 u` at `240`); chase camera `cam_d60 <= 0.1126 u` (`0.0598 u` at `240`) |
| `s_motion_tp_1s_flat_turn_6` | All 10 timelines | Pass | `0.0179–0.0982 u` (`120–240` & jitter); `0.4621 u` (`24`), `0.2642 u` (`40`); `cam_d60 <= 0.4629 u` |
| `pad.py` / `release.py` (`1P` + `pad_*`) | All 10 timelines | `40/40` `pad`, `50/50` `release` | `peak_error_deg <= 0.000375°`, `stops = 0`, `switch_ms = 66.67 ms` (`20/30/60/120/240`), `mouse_err <= 5.53e-7 rad` |
| `directions.py` (`fp/tp_eight_run_6`) | `60, 120, 240` + `80,240` jitter | `8/8` pass (`0` lag frames) | `<= 0.15 u` over `1228 u` (`1P`), `<= 0.14 u` over `1226.7 u` (`3P`) |
| `orbit.py` (`fp/tp_orbit_exit_walk_6`) | `60, 120, 240` + jitter | `7/7` pass | `d60 <= 0.098 u` |
| `mount.py` (`horse_{settled,gait,steer}_6`) | `60, 120, 240` | `9/9` pass | `max_rider_xy_error = 0.0`; `settled 95.076–95.123 u`, `gait 362.678–362.760 u`, `steer 95.130–95.140 u`; `horse_jump_6` `120/240` peak `z` within `0.020 u` (`1114.525` vs `1114.545 u`; 60 FPS `V#2659` failed to mount in setup) |

### Matched 60 FPS Retail controls (`V#2684–2693`)

All 10 matched 60 FPS Retail control comparisons completed with `hard_gate_failed = 0`:

| QA scenario | Retail | RC2 (`Build 120`) | Headline | Visual | State | Verdict |
| --- | --- | --- | --- | --- | --- | --- |
| `s_edge_control_pov_stop_run_retail` | R#2260 | V#2688 | `94.25%` | `89.33%` | `98.82%` | Partial match |
| `s_swim_control_level_retail` | R#1323 | V#2693 | `91.53%` | `83.15%` | `99.88%` | Partial match |
| `s_swim_control_level_jump_retail` | R#1488 | V#2692 | `90.38%` | `80.85%` | `99.87%` | Partial match |
| `s_edge_control_pov_stop_turn_retail` | R#2259 | V#2689 | `88.80%` | `84.69%` | `89.87%` | Partial match (vis up from `82.26%` on RC1) |
| `s_edge_control_stop_run_retail` | R#2262 | V#2690 | `82.21%` | `65.45%` | `98.54%` | Partial match |
| `s_edge_control_gait_retail` | R#1752 | V#2684 | `79.53%` | `67.05%` | `88.58%` | Diverged |
| `s_edge_control_stop_turn_retail` | R#2263 | V#2691 | `73.75%` | `54.58%` | `89.89%` | Diverged |
| `s_mount_control_walk_retail` | R#1616 | V#2685 | `73.13%` | `60.93%` | `79.05%` | Diverged |
| `s_mount_control_jump_retail` | R#1613 | V#2686 | `72.56%` | `59.79%` | `79.03%` | Diverged |
| `s_edge_control_pov_orbit_exit_walk_retail` | R#2465 | V#2687 | `72.42%` | `46.19%` | `98.07%` | Diverged |

### Multi-FPS Havok matrix (clean release Build 134, 17 scenarios)

* **`bPhysicsInterpolation = 1` (`60, 30, 120, 144, 240 FPS` + `VRR`, 102 runs, 0 crashes/hangs):** `13/17` scenarios passed `120/144/240 FPS` and `VRR` trajectory gates (`s_walk`, `s_bow_staves`, `s_g60_roxey_hearth_probe` [`0.66–0.71 u`], `s_g54_warehouse_moveto_probe` [`0.04 u`], `s_unlocked_fps_240hz_simulation_parity` [`0.16–2.11 u`], `s_phys_jump_slope_fall_damage` [`0.000 u` end], `s_phys_water_plunge_bob_arrow` [`0.48–1.41 u`], `s_phys_mounted_horse_gallop_turn_jump_slope`, `s_havok_alchemy_traps` [`1.96–2.60 u`], `s_phys_traps_dps_pushback_ragdoll` [`0.010–0.012 u`], `s_broadphase_transition_crash` [`0.04–0.89 u`], `s_triangle_pick_distance_scaling` [`0.02–0.37 u`], plus `s_combat_knockback_ragdoll_block` & `s_phys_ballistic_arrow_drop_push_cam` passing `120/144/240 FPS` at `0.001–0.26 u`).
* **Diagnosed matrix caveats (zero engine runtime crashes/regressions):**
  1. 12 `30hz` console-command scenarios failed because the `vibqa` shim Retail->shim text frame scaling (`f=68 -> 122`) fires `Enter` mid-string (`"25player.setav"`, `"100coc"` in `Harness.log`), whereas non-typing `30hz` checks (`s_walk` `0.166 u`, `s_bow_staves` `0.007 u`, `s_g60` `0.450 u`) pass.
  2. 4 `.ess` `retail_60hz_parity` hard-gate flags showed `98.29%–99.86%` binary parity (`parse_complete=True`, `95/95` Globals, `274/274` Quests, `0` skill/effect/created-form diffs), differing only in `1–2` background dynamic reference counts.
  3. `s_strafe` drifted `15.68 u` at 240 Hz due to Weye static/NPC obstruction contact during the 160-frame strafe; open-deck `eight_run_6` strafes agree within `0.016 u`.
  4. `s_water_swim_horse` agrees within `~3.4 u` across `120/144/240 FPS` vs `~27 u` from `60 FPS` over its ~193,000-unit route.
* **`bPhysicsInterpolation = 0` subset (`60/240 FPS`, 8 core Havok scenarios):** `6/8` scenarios passed cleanly (`s_phys_jump_slope_fall_damage` `0.0 u`, `s_phys_water_plunge_bob_arrow` `1.41 u`, `s_phys_traps_dps_pushback_ragdoll` `0.0119 u`, `s_phys_ballistic_arrow_drop_push_cam` `0.2363 u`, `s_combat_knockback_ragdoll_block` `0.1534 u`, `s_g54_warehouse_moveto_probe` `0.0425 u`); `s_water_swim_horse` showed the same `60 vs 240 FPS` swim offset; and `s_unlocked_fps_240hz_simulation_parity` completed gameplay + `qa_end` save (`end_pos` within `1.0 u` across 60/240 Hz) while triggering an intermittent process-shutdown heap exit (`0xC0000374` after `quit` on `V#8282` at 60 Hz [passed on recheck `V#8288`] and `V#8289` at 240 Hz).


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

## Priorities after RC2

1. **Measure real physical delivery.** Capture physical input and monitor response with a high-speed camera or equivalent latency equipment across FIFO VSync, software caps, and uncapped rendering under real GPU load.
2. **Investigate process-shutdown teardown under `bPhysicsInterpolation=0`.** Diagnose the intermittent `0xC0000374` quit-teardown dump seen on `s_unlocked_fps_240hz_simulation_parity` with `iRHIWorkerThreads=0` and `bPhysicsInterpolation=0` after clean gameplay completion.
3. **Eliminate remaining scenario edge discrepancies.** Investigate the `~27 u` 60-vs-high-FPS offset over `~193,000 u` in `s_water_swim_horse`, align `vibqa` `30hz` text typing scaling, and inspect the 1–2 dynamic background ref count deltas on `.ess` parity runs.
4. **Expand compatibility coverage.** Test additional skeletons, custom movement speeds, scripted actors, long sessions, and non-x64 targets (`#ifdef VIBLIVION` guards keep non-x64 layouts safe, though runtime verification remains x64-only here).

## Rebuilding and maintaining the evidence

The source commit is separate from this documentation. On a prepared Windows checkout, follow the repository build prerequisites for MSVC, SDL, OpenAL and FFmpeg. Run `python -I toolchain/build_x64.py --link` using the project's configured interpreter. Package the resulting `build/x64/Oblivion.exe` with `toolchain/tools/package_release.py windows-x64 physics-rc2` and the Windows runtime extras listed in the [release workflow](../.github/workflows/release.yml). The packaged game executable is named `Oblivion64.exe`. Keep debug symbols separately. Do not distribute a QA proxy, a diagnostic overlay, the original game's data files or a personal profile.

For future investigations save the source SHA, binary hash, manifest, effective settings, input log, player states, frame numbers, screenshots and comparison report together. Notice `src/FpsUnlock.cpp:123` (`ApplyPhysicsSettings`) retains a pre-existing clang-format line-break nit untouched outside this overhaul's edit scope.
