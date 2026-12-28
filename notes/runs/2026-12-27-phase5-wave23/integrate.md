# Integration, wave 23 (2026-12-27)

One clean build per target, then the wave 21 recipe: `app_sweep set FUNCTION`, two scoring runs and a CSV regeneration per round until a round gained nothing (P1..P14, S1..S14), `app_sweep apply P13 S13`, `progress.sh`.

| | cd04fcc (wave 21) | 886e2ca (wave 22) | wave 23 |
|---|---|---|---|
| PLAYER implemented | 11,615 (28.64%) | 11,585 (28.57%) | **12,139 (29.94%)** |
| PLAYER accuracy / progress | 96.39% / 27.61% | 96.35% / 27.53% | **96.51% / 28.89%** |
| PLAYER functions at 100% | 10,132 | 10,051 | **10,635** |
| STUDIO implemented | 11,127 (26.25%) | 11,101 (26.19%) | **11,633 (27.45%)** |
| STUDIO accuracy / progress | 95.58% / 25.09% | 95.56% / 25.03% | **95.71% / 26.27%** |
| STUDIO functions at 100% | 9,531 | 9,459 | **9,999** |

- Every `FUNCTION` marker is at 100% in the scored links, and no `STUB` is.
- Markers that were FUNCTION at cd04fcc and are not at 100% now: `ServerReplicator::OnReceive` (both targets, 98.33) and, STUDIO only, `SleepingJob::wake`, `Math::isDenormal`, `Math::isNanInfDenormVector3` and `httpGetPostWinHttp`.
- **OnReceive is a mistake of this wave:** Dictionary.h declares `operator>>(BitStream&, std::string&)` as a plain overload instead of naming the template Streaming.cpp specializes, so callers bind an undefined function. `ReceiverDictionary`/`ReceiverStringDictionary::receive` are affected too. Fixed in the next wave.
- The four STUDIO-only ones: `SleepingJob::wake` pairs a call with a shared_from_this twin; the other three were not examined.
