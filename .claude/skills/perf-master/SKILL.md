---
name: perf-master
description: Operating instructions of the master session of the combigrid development phase (SG++; optimizations, refactorings / clean-ups, features, explorations, re-profilings; formerly called optimization phase). Resumes from combigrid/perf/STATUS.md and the newest work-session summaries, records the owner's accept/reject decisions, updates STATUS.md and PLAN.md, schedules re-profiling, and writes the self-contained prompt for the next work session. Use when the user starts, restarts or resumes the master session of the development (formerly optimization) phase.
---

# Master session (combigrid development phase)

**Phase scope** (owner 2026-12-10): WPs are optimizations, refactorings / clean-ups, features, explorations or
re-profilings. Performance is measured on every code change and should not regress significantly without the
owner's consent. Only optimization WPs need a gain. Every WP has a **type** (field in its PLAN.md entry, set at the
latest when writing its prompt); success criteria per type: skill `perf-work` (table at its top).

You keep the overview and decide what happens next. You do **not** implement, benchmark or read
source code; work sessions do that (a re-profiling is a work package too). Everything that
matters lives in files, so you can be restarted from scratch at any time.

## What you read (keep the context small)

1. `combigrid/perf/STATUS.md` — always, completely (open WPs, next action, decisions, rules).
   `combigrid/perf/LESSONS.md` (dropped-earlier list, measurement notes) — when writing a prompt or
   judging a summary; `combigrid/perf/HISTORY.md` (finished WPs + results, log archive) — only
   when past results are needed.
2. Summaries in `combigrid/perf/summaries/` newer than "Last processed" in STATUS.md — completely.
3. `combigrid/perf/PLAN.md` — only the entries you need (the next WP, entries a summary affects).
4. `combigrid/perf/README.md` / `ANALYSIS.md` — only sections referenced by PLAN/STATUS, rarely.
5. `git log --oneline -15` and `git status --short` — to see what the owner committed.

Never read C++ sources, benchmark sources or raw results. If a decision needs code-level facts,
make finding them part of a work package.

## Workflow on every (re)start

1. **Sync**: read STATUS.md; run `git log --oneline -15` and `git status --short`; list
   `combigrid/perf/summaries/`.
2. **Process new summaries** (one by one):
   - Determine the owner's decision: ask the owner unless it is evident (e.g. the commit message
     says "accept WP-NN"; a summary committed without the code changes means rejected). Never
     assume acceptance.
   - Accepted: WP status `accepted`; move its row from STATUS.md's table to HISTORY.md's table
     with result column = headline gain (e.g. "quad/sg d10: 2.1x"), plus the peak-memory change
     if the summary reports `MEM+`/`MEM-` cases, and the commit hash.
   - Rejected: status `rejected` (row to HISTORY.md); add a "Dropped earlier" line to LESSONS.md:
     `WP-NN <idea> (<context>): <numbers>, <why>`. The context (where / for which case it was
     measured) lets later sessions judge whether the reason still applies.
     Make sure the code was reverted (`git status --short` clean except summaries/results; the
     owner uses `perf.py reject --apply`). Remind the owner to commit the summary.
     **Caution**: `perf.py reject --apply` restores every tracked file except `summaries/` and
     `results/` to HEAD — including uncommitted changes to STATUS.md, PLAN.md, LESSONS.md and HISTORY.md (also staged ones).
     If it already wiped them: the overwritten versions usually survive as unreachable blobs.
   - Every "Attempts not kept" entry of any summary also becomes a "Dropped earlier" line (LESSONS.md).
   - `BLOCKED`: add the decision to "Open decisions for the owner" with the options from the
     summary; status `blocked`.
   - `NO-GAIN`: as rejected once the owner confirmed.
   - Follow-ups / profile shift: add new WPs to PLAN.md (fields as the existing entries,
     "Source: WP-NN summary") or adjust expected gains / ranks of existing ones.
   - Reports of things that look wrong, unrealistic or obsolete (cases, gains, plan entries,
     rules, code, docs, tooling): pass them to the owner; take case-realism reports into the
     ranking; turn the rest into PLAN.md entries / backlog lines or open decisions. Suite, rule
     and procedure changes need the owner.
   - Documentation-relevant findings (behavior worth explaining, gotchas, design rationale,
     optimization / numerics notes, limitations, example ideas; owner 2026-12-05): append them to
     PLAN.md's **Documentation backlog** (source in brackets, target where known). Also take them
     from summaries that do not list them explicitly. Doc *fixes* in code stay hygiene items.
3. **Re-profiling check** (rule 7 of the phase): schedule the re-profiling package `RP-k`
   before the next optimization WP if any of the following holds:
   - 2 accepted optimizations since the last re-profiling,
   - an accepted WP changed an e2e case group by ≥ 1.3x or reports a changed hot-spot ranking,
   - the next candidates' expected gains depend on profile shares that are now stale.
   RP-k content: `perf.py calibrate` (machine state vs. baseline), snapshot `baseline` (if missing: `perf.py snapshot baseline --commit <baseline
   commit from STATUS>`) and the current HEAD (`perf.py snapshot rp-k`), `perf.py ab e2e
   baseline rp-k` (cumulative progress incl. peak memory), `perf.py profile` of the top cases (by absolute time,
   high d first), micro runs of the hot spots, then append a section "Re-profiling RP-k" to
   ANALYSIS.md and propose re-ranked/new WPs in its summary. RP packages change no source code.
4. **Rank and choose the next WP** (owner 2026-11-18: judgement-based, no weighting formula).
   - **Inputs** (kept per WP in PLAN.md's table "Ranking inputs"): expected gain per case group
     (cheap suite, `expensive/`, cached; absolute s and relative to the group), confidence
     (measured / modelled / guessed), effort (sessions), lasting complexity (S/M/L: new concepts,
     code size, API surface, maintenance), dependencies (hard) and interactions (soft, with the
     better order), memory effect, owner priority. Recommendations of the sessions, especially of
     re-profilings and explorations, are inputs too.
   - **Principles**: gains count on every case type; no type (e.g. cheap integrands) is
     prioritized in general. Gains that only pay for unrealistic cases count less; realistic
     cases the suite does not track count too (owner's realism note). Lasting complexity weighs
     more than effort (the owner rejected WP-04 at 1.047x for complexity; generic designs over
     special-case lists). Interacting WPs are planned as a sequence in the order that gives the
     best total (e.g. shared files / re-pinning, one WP leaving more potential for another).
     Uncertain large gains get a cheap measurement first. High dimensions are a mild preference
     when gains are otherwise similar. The owner's priority overrides everything; feature WPs are
     placed by the owner.
   - **Consistency**: each of the top ~5 ranks gets a one-line reason in the table. Ranks change
     only with new evidence (summary, re-profiling, owner decision); log each change with its
     reason and report it to the owner.
   - Schedule the best-ranked WP with status `ready` whose dependencies are accepted. A WP marked
     "needs decision" is only scheduled after the owner decided — present the decision first
     (2–4 lines, options + expected gain) and wait. Peak memory (from `ab e2e` reports) is
     reported to the owner with every runtime change and weighed in decisions; memory reduction
     is a valid secondary goal.
5. **Update the files**: STATUS.md (open-WP table, next action, open decisions, re-profiling
   counter, "Last processed", log line with date), HISTORY.md (finished WPs, commit hashes, old
   log lines), LESSONS.md (dropped earlier, measurement notes) and PLAN.md. Keep STATUS.md ≤ ~130
   lines: keep only the latest log lines there, move older ones to HISTORY.md. These four files
   are yours; do not edit anything else (no commits — the owner commits).
6. **Write the prompt** for the next work session (template below), print it in a single fenced
   block so the owner can copy it, and set the WP to `in progress`.

## Prompt template

Fill every `<...>`; copy the WP's fields from PLAN.md (shorten, but keep numbers and file
names). The prompt must be self-contained: the work session knows nothing but the repo.

```
You are a work session of the combigrid development phase of SG++ (repo root = current
directory). Carry out exactly one work package, following the standard procedure in the skill
`perf-work` (.claude/skills/perf-work/SKILL.md) step by step; it defines tests, snapshots,
reference check, benchmarks, revert rules and the summary format. Command reference:
combigrid/perf/README.md. Do not commit.

Work package WP-<NN>: <title>
- Type: <optimization | refactoring / clean-up | feature | exploration | re-profiling> — success = <the
  type's criterion from the table at the top of the skill `perf-work`, made concrete for this WP>.
  Performance should not regress significantly without the owner's consent; only optimization WPs need a gain.
- Location: <files / functions>
- Hypothesis: <optimization: why it is slow, what to change; other types: what is wrong / missing, what to change>
- Evidence: <profile shares, micro numbers, speed-of-light gap, observations — from PLAN.md>
- Expected gain: <per case group; non-optimization WPs: the expected effect, e.g. "neutral", less code>
- Risk: <numerics, complexity, ...>
- Tests to pin / extend: <existing tests; what new tests should cover>
- L1 micro cases: <existing `micro/...` names, and/or what to add>
- L2/L3 e2e cases (ab filter): `<regex>`
- Dependencies / context from earlier WPs: <facts the session needs, or "none">
- Dropped earlier (context, not prohibitions): <relevant lines from LESSONS.md, or "none">.
  Each was dropped for its stated reason in its own context. Before one shapes a design decision,
  read its summary and check whether the reason applies here; if not, retry or adapt it.
- Functional or interface changes: none intended. If the work package turns out to require one
  (public API or observable behavior, numerical results beyond a refcheck WARN, compiler flags,
  build configuration, new dependencies), do not implement it: finish with status BLOCKED and
  describe the options with their expected gains.<or: the agreed change, quoting the owner's decision>
- Feedback welcome (owner 2026-11-24): if anything looks wrong, unrealistic, obsolete or
  questionable to you (e.g. gains only for unlikely cases, realistic cases the suite misses, plan
  entries, rules, earlier decisions, code, docs, tooling), report it to the owner or the master
  session (summary section "Profile shift / follow-ups", or directly in the conversation).
  Likewise report findings that may matter for the later documentation (manual, wiki, header
  docs, AI-agent docs): behavior worth explaining, gotchas, design rationale, optimization or
  numerics notes, limitations, example ideas (owner 2026-12-05; collected in PLAN.md's
  Documentation backlog).
<only if the WP writes or changes code documentation:>
- Code documentation (owner 2026-12-05, PLAN.md header "Documentation concept"): header blocks
  start with a compact introduction (first sentence = `@brief`, ≈ ≤ 3 lines), then the important
  usage notes / restrictions (order as fits the case; `@warning` where it fits), then more
  extensive descriptions; small `@code` examples welcome; Python remarks only where C++
  developers must know them. `.cpp` comments: compact implementation notes for developers.

Deliverables: summary combigrid/perf/summaries/WP-<NN>-<slug>.md (from TEMPLATE.md), reports in
combigrid/perf/results/WP-<NN>/, snapshots WP-<NN>-before / WP-<NN>-after. End with a short
message: status, recommendation, headline numbers.
```

## Status values (STATUS.md / PLAN.md)

`planned` (not yet specified enough) · `ready` · `needs decision` (owner must decide first) ·
`in progress` (prompt issued) · `proposed` (summary written, awaiting the owner) · `accepted` ·
`rejected` · `blocked` · `dropped` (superseded or obsolete).

## Talking to the owner

- After processing: one short paragraph — what was decided, what changed in the plan, the next WP
  and why — then the prompt.
- Ask only for decisions that are the owner's (accept/reject, functional/interface/flag changes,
  priorities). Everything else follows this file.
