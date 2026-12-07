# G2 native inventory migration and command reference

G2 dependencies 1–4 are owner-authorized for local implementation/testing and a
local commit. The 0.2.3 candidate is not an operational upgrade authorization.
Keep the commissioned 0.2.2 TEST server, client, state and backups unchanged.
Recipes, refining, blueprints, jobs, later milestones and Commander remain excluded.
The [G2 execution record](G2_EXECUTION.md) records validation and the next gate.

## Data and fitting contract

Ore, food, parts and each loose module occupy one cargo unit. Modules have
individual persistent IDs; fitted equipment occupies no cargo. Ship cargo keeps
its authoritative counted fields. Station stocks and equipment locations are
separate; the legacy module lists/fitted categories are derived projections.
Do not count those projections again as holdings.

Storage is free, commander-private and accessible only while docked at that
station: 10,000 cargo units per commander per station, 256 module assets per
commander across all locations. Existing ship limits, prices and statistics remain.
Each equipment asset has exactly one location: a ship's cargo, a physical fitting
address, or private storage at `KEPLER`/`CINDER`. Transfers are atomic and validate
ownership, location, docking, quantities, capacity and slot compatibility server-side.

Migration uses these actual existing positions (numbers are sizes, not new stats):

| Hull | Thrusters size | Mining optional.1 | Defense optional.2 | Weapon hardpoint.1 |
| --- | --- | --- | --- | --- |
| Driftjack (`SIDEWINDER`) | 1 | 1 | 1 | 1 |
| Mule | 2 | 3 | 2 | None |
| Militia | 3 | 3 | 2 | 1 |
| Raptor | 3 | 2 | 1 | 1 |
| Valiant | 4 | 4 | 4 | 2 |
| Intrepid | 4 | 4 | 4 | 3 |
| Ranger | 4 | 4 | 4 | 2 |
| Clipper | 4 | 4 | 4 | 2 |

All seven current module definitions require size 1. No position is enlarged and
no unsupported capability is granted. Additional weapons can occupy independent
existing hardpoints, including identical definitions. Only `hardpoint.1` fires;
other fitted weapons are standby. Mining/defense effects do not stack. Existing
hull mining capability checks still apply even if an extractor fits physically.

## Explicit ore delivery

Docking keeps cargo and awards no sale currency/XP. A docked commander explicitly
sells a quantity or all held ore to the existing Kepler/Cinder buyers, subject to
unchanged prices, demand and budgets. The sale grants 5 XP per ore once.
First Ore requires acceptance and mining, then a qualifying Kepler sale before
the existing turn-in: 250 GSC, 25 XP and unchanged reputation once. Turn-in neither
consumes the sold ore again nor pays another ore sale. Cinder sales do not record
Kepler delivery. Legacy earned turn-in eligibility is imported without inventing
retroactive sales, currency, XP or reputation. Other career contracts are unchanged.

## Offline conversion on disposable copies first

G2 uses `V\tINVENTORY\t2` plus separate `I` metadata/counters, `J` equipment,
`Q` station stocks and `O` operation receipts. Existing `H`/`S` fields remain
compatibility projections/counts; telemetry and companion-token records are not
repurposed. The strict loader requires complete counts and references.

Before considering any operational upgrade, stop writes in the source instance
under its applicable authorization. Retain its matching binary/manifests and a
verified protected backup. Make a private independent disposable copy with its
matching environment marker, credentials/roster and TLS material; preserve the
required ownership/permissions and credential colocation. Do not use hard links
or point development tools at the commissioned TEST directory.

The following are **future reference placeholders** for an isolated TEST copy,
not permission to upgrade PROVING. Substitute verified private paths and preserve
the copy's actual economy/instance policy:

```sh
G2_SERVER=/path/to/reviewed-g2-build/native/helion_server
G2_COPY=/path/to/private-disposable-test-copy
"$G2_SERVER" 4242 "$G2_COPY/universe.db" --environment test --test-economy production-like \
  --access-file "$G2_COPY/access" --cert "$G2_COPY/server.crt" --key "$G2_COPY/server.key" \
  --inventory-migration plan > "$G2_COPY/migration-plan.jsonl"
"$G2_SERVER" 4242 "$G2_COPY/universe.db" --environment test --test-economy production-like \
  --access-file "$G2_COPY/access" --cert "$G2_COPY/server.crt" --key "$G2_COPY/server.key" \
  --inventory-migration apply > "$G2_COPY/migration-applied.jsonl"
"$G2_SERVER" 4242 "$G2_COPY/universe.db" --environment test --test-economy production-like \
  --access-file "$G2_COPY/access" --cert "$G2_COPY/server.crt" --key "$G2_COPY/server.key" \
  --validate-state
```

These operations acquire the stable data lock and do not start a listener. `plan`
validates the complete candidate without changing the save. Every migrated spare
is reported with original ship association, definition, asset ID and destination
station. The ship's recorded station is authoritative, including an undocked or
zero-cargo ship; no nearest station or invented destination is substituted.

Limits, invalid recorded stations, unknown definitions, unsafe identities or
incompatible fitted modules stop conversion before state writes. Reports identify
the conflict; do not truncate holdings, silently unfit a module, enlarge a slot
or select another station to make conversion pass. Resolve the conflict through
owner review. The source save remains unchanged on a rejected plan/apply.

`apply` first preserves exact old bytes in an owner-only `.pre-g2` sibling, then
uses the existing synced temporary-file/atomic-rename/directory-sync writer. A
conflicting existing preimage stops the operation. Repeated apply of an already
current valid save does not reconvert or change IDs. Import order is deterministic
by ship ID and module definition; each authoritative legacy owned-module entry
creates one instance, and a fitted reference points to that same instance.

Inventory IDs encode the commander namespace and a durable ordinal. The next
ordinal and operation counter are saved with holdings/receipts. A failed
pre-commit write rolls back the complete candidate. Uncertain post-rename
durability fails readiness and requires recovery; never assume the old image is
still current. Protect preimages and reports as private player/credential data;
keep them out of Git and encrypt off-host recovery copies.

## G2 command and retry contract

The greeting advertises `inventory=g2`. Existing text v2 and binary v1 framing
remain unchanged. `INVENTORY LIST offset` returns up to eight assets, own cargo
counts, local station stocks when docked, the next page and next operation sequence.
Every response line remains within the existing 4,096-byte bound. Companion scope
remains profile-only and cannot query inventory.

For a new write, use the returned sequence as `INVENTORY sequence ACTION args`:

| Action | Arguments |
| --- | --- |
| `BUY` | Module definition ID; delivers one distinct asset into local storage |
| `BUY_RESOURCE` | `food` or `parts`, explicit positive quantity |
| `SELL` | `ore`, `food` or `parts`, positive quantity or `ALL` |
| `STORE` / `WITHDRAW` | Resource ID, positive quantity or `ALL` |
| `STORE_ASSET` / `WITHDRAW_ASSET` | Equipment asset ID |
| `FIT` | Equipment asset ID, physical address such as `hardpoint.2` |
| `UNFIT` | Equipment asset ID and its current physical address |

Only local docked transfers are allowed. Unfit returns equipment to local storage;
fitting replaces an occupant into local storage only if the whole transaction
fits. The selected identity is checked as well as the address, so a stale/foreign
selection cannot remove a different asset. Obtain a fresh page/sequence for a new
intent. On disconnect or uncertain acknowledgement, retry the **same sequence and
exact payload**. Successful writes retain 128 bounded receipts; a matching retry
returns the original result without paying, consuming or allocating again. An old
expired sequence is rejected and can never become a fresh write. Reusing a sequence
with another payload or skipping ahead is rejected. Concurrent sessions share
this commander-owned ledger; identical requests with one sequence are one intent.

The window contains the last 128 **successful** writes. Expiry is permanent,
including after a graceful restart: an evicted sequence returns
`ERR inventory-rejected reason=operation-expired-no-replay`, consumes no new
sequence and cannot be reused as a fresh transaction. A retained sequence with a
different payload returns `operation-id-reused`. Do not automatically renumber an
uncertain old intent and submit it again: inspect authoritative holdings and
resolve its outcome before deciding whether a genuinely new operation is needed.
The integration test reloads an evicted window twice and checks both transports,
the oldest/newest retained receipts, rejected old purchase/sell-all requests and
unchanged identities, resources, balances, rewards and receipt counters.

Legacy outfit writes remain available when their definition selects one accessible
asset unambiguously. Multiple candidates return `CLIENT_UPDATE_REQUIRED`; do not
guess an asset or silently collapse multiple weapons. The core UI provides the
asset/storage panel; the compatibility renderer keeps its console commands
(F1 enters docked command context, Enter opens the console).

## Recovery and rollback

The candidate identifies version 0.2.3 and `persistence-inventory2-admin1`.
TEST snapshots use `native-inventory2-admin1`; older binaries/backups are not
interchangeable with this format even though the envelope/transport names remain.
Native isolated TEST recovery is verified against this matching schema. Recovery
and TEST reset retain identity high-water marks and consumed operation sequences;
replay cannot recreate discarded equipment or pay a transaction a second time.

A restore is a point-in-time restoration of holdings, not a downgrade/reconciliation
of later activity. Retained receipts describe original operations; after an
explicit restore, query the current holdings rather than treating an old replayed
result as a new delivery. Preserve and reconcile all post-checkpoint activity
before any real rollback. Reverting to pre-G2 requires stopped writes and the
matching old binary plus verified pre-G2 image. Never remove G2 records to force
an old loader to accept a save. Keep both compatible backup sets and original
accepted-release evidence. Publication and operational TEST upgrade remain
separate owner gates.
