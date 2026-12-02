# Changelog - Cool-down Lap

## 0.39.5 (2026-11-15)
- Fix (test 2026-11-15): P2 / P3 are now seen finishing. After the player's finish a car's lap counter stops at the race distance and only its lap fraction wraps (0.95 to 0.03), so the 0.39.4 lap-count test never fired and the podium cars were neither sent nor parked (the cool-down ran to its 300 s limit). Crossing the line is now tracked every frame for every car. Not tested in game.

## 0.39.4 (2026-11-15)
- Fix (test 2026-11-14, tested in game: the 0.39.3 flashback / replay stand-down, run A, B and C OK): the cool-down no longer ends with "everyone parked in parc ferme" while the podium cars that have not finished yet are still driving. P2 / P3 are sent into the pit lane when they cross the line (the log lists the ones still to come) and the end check waits for them, within the time limit.
- Fix: no more "no cool-down: not in the race phase cool-down / over" line for your own car while the cool-down runs or is over.
- Fix: the lap to the grid (race warm-up) ends after 1.6 laps if your car has not parked: the game counts those laps as race laps, with a 5 lap race the chequered flag came during the warm-up and the real race never ended. Not tested in game.

## 0.39.3 (2026-11-14)
- Fix (5 player reports: game freeze / watchdog exit): a flashback or replay during the cool-down made the game ask for the handover of your car again and again while the addon kept refusing it, until the game's signal timed out. Now the cool-down stands down for the rest of the session at the first flashback or replay: holds, boards and pit lane sends are taken off and the game's own end of the race goes through.
- Fix: parc ferme P1/P2/P3 are only cars that have taken the chequered flag. A car still on its last lap is picked when it finishes (before: cars on lap 4.6 of 5 were picked and sent to the pit lane).
- Fix: with an old Race Start (before 0.38) that still contains its own cool-down, this Cool-down Lap stays off (one cool-down only) and the log says: update Race Start to 0.39.2 or turn its cool-down off.
- Fix: no cool-down outside race sessions (Time Trial 'return to garage' counted as a finish); every game hold is released when a session ends.
- Fix: when the AI podium cars have stood in parc ferme for 60 s, the cool-down ends so the results come.
- The controller hook no longer applies Race Start's warm-up rules in this addon. Not tested in game.

## 0.39.2 (2026-11-14)
- Log (player logs 10-13 Nov): during the cool-down the game asks every frame to hand your car to the AI and the addon keeps it with you; each refusal was one log line (100-125 lines a second, up to 16,000 per race). Now one line, then one summary line every 10 s. Not tested in game.

## 0.39.1 (2026-11-11)
- Stability (code review of 0.39.0): when "AI stays behind the winner" is switched off during the cool-down, the cars it is slowing are let go at once (before: held until the cool-down ended).
- Stability: the cool-down state is fully reset before the cool-down counts as running (the game's controller hook and the update can run at the same time; a car held in that moment could stay held).
- "AI stays behind the winner" now only slows cars behind or alongside the winner (at most 1 m ahead, was 8 m): a car is never braked in front of him.
- Stability: the cool-down can no longer be started twice at the same moment (finish call and controller hook); the second call waits and then leaves your car with you.
- Terminal Damage (#19): cars that park in parc ferme after the cool-down (option "Top 3 always to parc ferme") are reported as parked too.
- With the 0.39.0 options off nothing changes. Not tested in game.

## 0.39.0 (2026-11-11)
- New option "AI stays behind the winner" (off by default, with a time window, default 60 s): finished AI cars that come up behind or alongside the winner on the cool-down lap are slowed to his speed with the game's own hold in short pulses instead of passing at full speed. Never your car, never a car that is still racing. Log: `cool-down escort: ...`. Not tested in game.
- New option "Top 3 always to parc ferme" (off by default): the AI top 3 park in parc ferme also when the cool-down ends at the pit entry or on time; parking goes on for up to 120 s after the cool-down, then a top-3 car still in the pit lane stops where it is instead of driving into its garage. Log: `parc ferme after the cool-down: ...`. Not tested in game.

## 0.38.11 (2026-11-10)
- Stability (code review 2026-11-10): same fixes as Race Start 0.38.7 in the shared code (queue bound, per-session state).

## 0.38.10 (2026-11-10)
- Flashback on the cool-down lap: a flashback back to before the finish line calls the cool-down off (the cars it parked or held are let go, the boards go away) and it starts again when you cross the line. A flashback after the line changes nothing. Works with and without Session Watch (a jump back of your lap position counts too). The log says `cool-down: flashback ...` and `called off ...`.

## 0.38.9 (2026-11-10)
- Stability: if the game holds your car's throttle on the cool-down lap (its start hold, which feels like the traction control cutting in), the hold now comes off; the log says so (`cool-down: vehicle N start hold ...`).
- Fix: after the cool-down ended, choosing Spectate could start a second cool-down in which nobody drove your car. The cool-down starts only in the race now.
- Fix: a flashback that undid a DNF could still leave you without a cool-down when the game restored the car a frame late.
- Stability: thread-safe cool-down state (the game's controller hook and the update can run at the same time), checks on the car id.

## 0.38.8 (2026-11-08)
- Works together with Terminal Damage (nyannoying1337/f1-25-terminal-damage#19): Cool-down tells other addons through a small shared memory block that your race is over at the chequered flag (it holds back the game's handover they listened for), and which AI cars it parks in parc ferme. Terminal Damage can read it so no failure or pit call comes during the cool-down lap, whatever the order the addons load in.
- Fix: when another addon (Terminal Damage) keeps a terminally damaged or retired car yours, Cool-down no longer counts you out of the race: a car that limps to the flag gets its cool-down lap. You are out only if the game really took the car.

## 0.38.7 (2026-11-06)
- Fix (#81, "it won't let me drive on the cool-down lap"): a crash that the game counts as terminal damage (or a retire / disqualification) took the cool-down away for the rest of the race, also when a flashback undid it. At the finish the game's own AI then drove your car home. The mark is taken off now when the game gives the car back, and after a flashback your car's flags decide.
- Fix (#81): after a Time Trial or qualifying session in the same game run, an AI car could count as "your car" in the next race. The first car the game gives to you in a session replaces the old one.
- Log: when your finish gets no cool-down the log says why (off, out of the race, not in the race phase, already over). If the cool-down still does not let you drive, send the launcher log.

## 0.38.6 (2026-11-06)
- Fix (#81): "ends when: pit lane entry" did nothing. After the flag the game's pit lane system no longer takes your car (a finished car is "not active in the session"), so the addon's only signal never came. The cool-down now ends when your car reaches the pit entry on the lap; it cannot tell whether you turned in. Without a known pit entry it ends at the line.
- Fix (#81): outside the top 3, "stop in the pit lane" never counted for the same reason, so the cool-down ran to its time limit. Stopping after the pit entry counts now.
- Your finish only goes to the AI while the Autopilot test switch is on.
- Log: your car's controller flags in the cool-down, for the report "it won't let me drive" (#81, cause not found yet). A NOT_IN_SESSION flag left on your car is taken off.

## 0.38.5 (2026-11-02)
- Fix (#50): the game's last in-game update of the warm-up race (right after Race Start's restart) no longer counts
  as the race start: the warm-up counts for 3 s after Race Start last reported it.

## 0.38.4 (2026-11-02)
- Fix (#9): with Race Start's warm-up on, the warm-up drive no longer counts as the race start for the cool-down part.

## 0.36.6 (2026-11-02)
- Performance: the memory checks of the game's big heaps are now shared by all game threads (before: one table per thread, and the game runs the in-game update on changing threads). Test of 0.37.4: about 6 ms per in-game update, 60 -> 27 fps.

## 0.36.5 (2026-11-02)
- No cool-down lap after a DNF: when your car is out of the race (terminal damage, retired, disqualified), the addon no longer asks you to drive to parc ferme; the game's own end of race takes over.

## 0.36.4 (2026-10-31)
- Parking at your parc ferme board is easier: stopping within 8 m counts (was 2.5 m); the hint says how far ahead / behind and to the side the board is, every second from 40 m, and 'here - stop' inside the 8 m.

## 0.36.3 (2026-10-31)
- Speed for 'parked' and for the hold check is measured from the car's movement (the game value read before was wrong, about 20 km/h always): parking in parc ferme is detected again.

## 0.36.2 (2026-10-31)
- A player who drives himself keeps his car over the line (before, one finish path always handed it to the AI).
- Parc ferme: the game's own hold (as under the red flag) stops the top 3 and the parked player instead of our per-frame pin; no slide onto the board. If a car still rolls after 5 s the old pin takes over (logged).
- Manifest category 'utility'.

## 0.36.1 (2026-10-31)
- Rebuilt on the current shared source (race start / pit lane start changes of 2026-10-31); cool-down unchanged.

## 0.36.0 (2026-10-31)
- Now its own addon again (split out of Race Start, replaces Cool-down Lap 0.4.x).
- Built for Swofty Launcher 1.6.10; own hooks checked offline on the F1 25 exe.
