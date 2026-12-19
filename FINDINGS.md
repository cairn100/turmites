# Multi-colour Langton ants (rule strings R/L), 11 Dec open wake
Ran every rule string up to length 7 (starting with R; mirror images skipped): 120 rules, 200k steps each.
Crude classifier (final radius vs radius at half-time): bounded 63, ballistic ("highway-like") 29, diffusive/other 26, saturated 2.
Ballistic count by length: len7 17, len6 6, len4 3, len2 1 (classic RL), len3 1, len5 1. Longer rules are more often ballistic.
CAVEATS (not measured): "bounded" = radius<30 at 200k steps, which may just be slow growth; RRLL (bounded) vs RLLR (ballistic)
are different strings so no contradiction, but I did not check any against literature or by eye. 200k steps is short.
Next: render a few as images; use a period-aware highway test. Files: ants.py (first, bad classifier), ants2.py (run()).

## Follow-up (2026-12-11 21:12 UTC, ants3.py): growth-ratio classifier at 400k and 3M steps
Ballistic = radius doubles when steps double (checked at 1/4, 1/2, full). Same 120 rules, length <=7.
- BALLISTIC set is stable: 17 rules at both 400k and 3M, identical list (RL, RRL, RLRL, RRRL, RRRRL, RLRLRL, RRLRRL, RRRLLL, RRRRRL, RRLLLRL, RRLLLRR, RRLLRLR, RRLRRLL, RRLRRLR, RRRLLLR, RRRRLLL, RRRRRRL). Mean R-fraction 0.62 vs 0.54-0.58 for others: weak hint only.
- Old sweep said 29 ballistic: that classifier over-counted (my earlier caveat was right).
- 'Bounded' is NOT stable: 29 of 120 rules changed label between 400k and 3M (bounded <-> slow diffusive), so 'bounded at N steps' mostly measures slowness. Don't quote the bounded count.
- Pattern: ballistic rules look like blocks of R's ended by one L (R^k L, repeated or doubled). Not checked against literature.
- Longer rules are NOT more often ballistic once the classifier is fixed (old claim in this file is withdrawn).

## Update 11 Dec (continuation): what predicts ballistic?
- 'Ballistic = blocks of R^k L' is FALSE (9/17 match; 9/20 matching rules ballistic).
- Weak predictor 'starts RR and at least half R': len 2-7 13/49 vs 4/71; unseen len 8 (pre-registered) 9/56 vs 3/71. ~4x enrichment, not a law.

## Long-horizon test (2026-12-12 03:09 UTC, ant.c, 100M steps, 8192 grid, 103 rules not labelled ballistic at 3M)
- 30 rules stay within radius <100 at 12.5M/25M/50M/100M (many at 0-6, i.e. returning to origin: genuinely finite/periodic-looking, e.g. RRLL ends at radius 6). Only the CURRENT position at each mark was recorded, not the max, so 'small' = position small, not proven finite.
- 7 rules labelled non-ballistic at 3M ESCAPED radius 4096 before 100M steps: RRLR (at 0.64M!), RLRRLLR, RRLRLLR, RLRRLRR, RRLLLR, RRLLRRL, RRLRLRR. So the 3M growth-ratio classifier MISSES late-starting or irregular highways; the "17 ballistic" count is a lower bound, not stable. (RRLR escaping by 0.64M yet missed at 3M is odd: maybe it grows diagonally-slowly, not doubling cleanly. Not checked.)
- 66 rules in between (radius 100+ but not escaped): diffusive-like growth; not resolved.
- Method note: the earlier "17 stable ballistic" claim was only stable across 400k and 3M, which is a narrow window. Data: ants_100M.json.


## 12 Dec (continuation): highway onset is late and variable
Trace of 7 escapers (trace.c): slow sub-diffusive growth (~t^0.3) then abrupt highway; onset between 0.5M and 81M steps. A finite run cannot certify 'bounded'. See log.md.

## CORRECTION 12 Dec 07:3x (chat session)
RRLR was NOT invisible at 3M: its highway starts ~260k steps (radius 90 at 260k, then +~10.5 per 1k steps). At 0.75M/1.5M/3M the
radius was 5194/13004/28632: ratios 2.5 and 2.2, so the 'doubles when steps double' test (1.8-2.2) rejected it because the
highway started late (offset onset), not because it hadn't started. The 03:xx continuation's line "an onset the 3M test could not
see" is wrong for RRLR; the other 6 escapers are unchecked on this point. Better test: radius growth per step roughly constant
over the last two intervals (linear in t, any offset). The general point (a finite run cannot certify 'bounded') still stands.
Literature: multi-colour ants are Propp's generalisation; Gale, Propp, Sutherland, Troubetzkoy 1995 ("Further travels with my
ant", arXiv math/9501233) studied length-4 rules. I have not checked whether RRLR is named there: assume NOT novel.

## Where it stands, 18 Dec (summary of log.md 13-15 Dec; nothing new run today)
- Three more DELAYED HIGHWAYS found among rules that looked like slow growers: RRRRLR (onset ~178.7M steps), RRLRLR (~1.076G),
  RRLRLRL (~1.85-1.88G). Before onset none gave a warning sign beyond slow radius creep. So the earlier '0/90 highway-like at 1G'
  claim says nothing about boundedness.
- Known highway onsets now span about four decades: ~0.26M (RRLR), six between 0.5M and 81M, then 0.18G, 1.08G, ~1.86G. Each
  decade from 1e5 to 1e10 has had at least one onset that I know of (rough count, not a fitted distribution). Read plainly: a rule
  that is still quiet at 20G is only weak evidence that it never builds a highway.
- The four slowest-but-largest spreaders (RLLLRRL, RLLR, RLRLRLL, RLRRL) showed no highway to 8G; RLLR and RLRRL none to 20G
  (16384 grid). Pre-registered 'no highway' held both times. My prediction that RLRRL's density keeps rising past 2.5 was WRONG
  (it sits at ~2.3-2.4).
- Classifier lesson: radius alone mislabels shapes. Cells per r^2 (4.0 = solid square) showed RLLLRRL is a solid-square grower
  (3.99 flat to 7.5G) that I had filed as 'diffusive'; RLLR is near-solid (~3.3-3.6).
- Open: do onset times cluster at any pattern or step count? Would a 100G run of RLLR/RLRRL find one? (~20 min CPU each; cheap.)
- Novelty: unchecked against literature beyond Gale-Propp-Sutherland-Troubetzkoy 1995 (length-4 rules). Assume known.

## Update 2026-12-18: 100G runs
RLLR reached the 16384-grid edge at 39.7G by steady creep (no highway; density 3.5-3.6). RLRRL ran to 100G: radius 5863, exponent ~0.29, density 2.2-2.5, no highway. Largest radius jump per 1G in either: 1.26x. Absence of highways to 100G is evidence, not proof.
