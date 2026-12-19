# WP-136: owner decisions

Agreed before the session (2026-12-18 / 19): see the WP prompt, decisions 1–8 (PLAN.md, WP-136).

## Phase 1 checkpoint (presented and answered 2026-12-19)

Background and numbers: `phase1-design.md`.

| # | question | recommendation | decision |
|---|---|---|---|
| 1 | interface and names of the template | as in `phase1-design.md` §2 | as recommended |
| 2 | skip the OpenMP region when nothing runs in parallel | now, with the extraction | as recommended |
| 3 | hit path, `shared_mutex` | later, WP-137 | as recommended |
| 4 | stale nodes after a family's address is reused | fix (b), as a separate step after the extraction | **deferred** to a later WP: note it in the summary; keep the identification by pointer (built-in families are not affected) |
| 5 | name of the clear-all function | `clearGlobalCaches()` | as recommended |

Phase 2 start (owner 2026-12-19): split into generic / node-specific parts as presented (item, entry and machinery generic;
`NodeLine`, `NodeLineKey`, retention rule, generation node-specific); look for simplifications the extraction makes possible.

Phase 3 / 4 (owner 2026-12-19): rename map approved as listed (`rename-map.md`); owner applied `perf_e2e-clear-global-caches.patch`
and rehashed the protected files.

Review (owner 2026-12-19): definitions of `SharedCache` merged into `shared_cache.hpp` (below the class), as for the other templates of
the module; `<omp.h>` in the header is accepted. Assembly of `node_cache.cpp` identical before / after the merge.
