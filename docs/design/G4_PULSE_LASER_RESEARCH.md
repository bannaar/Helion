# Approved G4 Pulse Laser time research

The owner approved this bounded implementation from accepted main `203a445` and
subsequently narrowed this resumption to completing the candidate and one review
PR with a reviewable TEST upgrade package. Merge and live cutover are outside this
resumption; physical normal-duration acceptance remains pending.
This replaces the earlier proposed G4 time-research defaults only. Rarity, material
efficiency, new products, markets, careers and unrelated economic changes remain deferred.

| Upgrade | Incremental fee | Productive research | Total reduction | Assembly |
| --- | ---: | ---: | ---: | ---: |
| Level 0 | — | — | 0% | 720s |
| Level 1 | 250 GSC | 600s | 5% | 684s |
| Level 2 | 500 GSC | 1200s | 10% | 648s |
| Level 3 | 1000 GSC | 2400s | 15% | 612s |

Only an owned Pulse Laser original at Kepler can advance, one level at a time.
The original still costs 15000 GSC. Supplier copies remain 50 GSC, one run, level 0.
Original copying remains 50 GSC/60 productive seconds. Materials, yields, assembly
fee 40 GSC, refining/component times, weapon statistics and non-transferability stay
unchanged. The starter route remains 107 GSC with its existing inputs/surplus.

Research shares the existing one-active/one-queued commander lane. Acceptance
atomically reserves the fee and original, expected level, next level and immutable
policy/recipe facts. Currency is removed from spendable balance on reservation and
accounted as consumed once at start. Queued cancellation refunds it; active
cancellation forfeits it with no upgrade. Ready research cannot be cancelled.
Queued, active and ready research lock the original until cancellation or claim.
Claim changes level exactly once, alongside the durable operation receipt/job state.
Existing manufacturing/copying locks keep their established completion semantics.

Each manufacturing job pins accepted fee, recipe/policy revision, blueprint level,
source original, acquisition fact and effective duration. Copy jobs pin the same
parent facts before taking the lock. A copy's inherited level and research-event
prefix never change when its original advances. Copies cannot be copied/researched.
An original has at most three durable research-claim event identities, with no
growing descendant list. Existing acquisition provenance is retained; migration
marks historical creation events unknown rather than inventing dates or purchases.

Assembly uses integer milliseconds and ceiling division in basis points:
`ceil(baseMs * (10000 - 500 * level) / 10000)`. Quotient/remainder arithmetic avoids
an overflowing intermediate product, validates levels and checks bounds. There is
no floating-point or wall-clock reduction. Persisted monotonic productive time
continues while a player is offline, pauses during server downtime, and uses the
existing conservative checkpoint/restart behavior.

Native candidate 0.2.6 explicitly adds industry schema2 and capability `g4-time1`.
See [migration and rollback](../development/G4_MIGRATION.md) and
[execution evidence](../development/G4_EXECUTION.md). Full client sanitizer coverage
is not implied by server-only sanitizer checks. Existing graphics remain proposed art.
