# Investigating a regional disappearance

A save comparison showed a burst of wild animal losses near a returning player. A recent restart appeared to prevent the losses. The working hypothesis was that elapsed stasis time and movement outside the original NPC volume both mattered.

## Evidence

On ASA 101.26 the loaded Ceratosaurus and Deinotherium classes had a 3,600-second outside-volume interval, two other stasis destruction intervals of zero and automatic unstasis destruction enabled. The restored Ceratosaurus had a different current and original volume. The first server scan measured about one second since stasis entry for the sampled animals after reload.

In the first replay a deterministic coordinate partition assigned each animal to one group. The target Ceratosaurus was intentionally assigned to the long untreated group. The lab changed elapsed stasis time and called the native wake method. A separate experimental group used a temporary 24-hour interval. The follow-up scan compared actor names after 20 timer ticks.

| Simulated elapsed time | Interval during wake | Animals | Missing |
|---|---|---:|---:|
| 3,500 s | Stock 1 hour | 321 | 4 |
| 3,700 s | Stock 1 hour | 327 | 100 |
| 3,700 s | Experimental 24 hours | 314 | 0 |

In the long untreated group, 99 of 100 outside, 0 of 199 inside and 1 of 28 with unknown origin disappeared. All four early losses had unknown origin. An animal was classified as outside if a recorded origin was absent from its current membership list, including empty lists.

For the second replay we restored the same pre-join save and loaded the production DLL. All **962** matched animals received 3,700 simulated seconds with no manual interval override. The plugin logged **959 extensions and 0 lookup errors**. All 962 were present at follow-up, including the 100 missing from the long untreated group.

[Grouped paired outcomes](replay.csv) give the sample counts without publishing a save, identifiers, coordinates or raw logs. Each row represents a group of animals with identical outcomes. The seconds and manual extension columns describe the first replay only.

## Recheck on another server

1. Preserve an immutable snapshot before a known loss. Match pre/post actors by GUID and verify the identity of the target on reload.
2. Prepare two isolated runs from that snapshot with identical server build, API, mods and settings. Enable the plugin in only one run.
3. Keep the region inactive for more than an hour of running time in both runs. Avoid a restart between idle time and activation. Save immediately before entering, follow the same route and save again at 30 seconds and five minutes.
4. Compare surviving original identities, new spawns and separate control regions. Record the plugin counters and classify origin membership when available.
5. Check server tick time and longer-term population trends. Remove the plugin on the clone and confirm normal startup and saving.

This natural activation protocol is a follow-up to the accelerated replay. The controlled result supports one mechanism on one build. The experiment did not measure long-term ecosystem balance, explain every loss, or establish that a natural login reproduces every detail of a direct wake call.
