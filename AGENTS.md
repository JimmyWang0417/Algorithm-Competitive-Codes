# Local Codex Instructions

- For debugging competitive-programming solutions, do not modify source files unless the user explicitly asks for code edits.
- Prefer finding and explaining counterexamples. Put generated counterexamples in the location specified by the user.
- If the user asks to debug but does not specify where to place counterexamples, ask for the target location before creating files.
- It is OK to compile and run programs, inspect statements, and compare against brute force or checkers, as long as source files are left unchanged.
- Preserve the user's own debugging practice: explain the failing condition and the minimal counterexample, but avoid applying the fix directly.
- Do not point out where the code is wrong, identify buggy lines, or explain the root cause unless the user explicitly asks for that level of diagnosis.

## Competitive-Programming Template Style

- Before adding or reorganizing files under `Templates/`, inspect the corresponding part of `../Competitive-Programming-Templates` when it is available. Treat that repository's existing file granularity, encapsulation, naming, method order, and arithmetic style as the design reference.
- Preserve the established order inside an existing template. Add a new method at the end of its natural group, or at the end of the containing type when there is no matching group; do not place it near the top merely because it calls an earlier helper.
- Follow the surrounding code's modular-arithmetic convention exactly. Do not introduce a generic residue-normalization helper such as `norm`, ad hoc `+mod` or `-mod` corrections, or conditional normalization such as `if (x < 0) x += mod`. Keep signed intermediate residues when the surrounding template does, and normalize only at the established result boundary.
- Keep generic mathematical algorithms independent of one particular data representation. In particular, a Hensel-lifting interface must accept `f` and `f'` from the caller instead of deriving the derivative from a coefficient container.

## Online Judge Submission Synchronization

- When synchronizing accepted submissions from an online judge, preserve every existing local solution. If a target problem already has a local file, do not replace or update it even when the remote accepted submission is newer.
- When the remote account has multiple accepted submissions for one problem, use the accepted submission with the greatest submission ID, unless the judge provides a more authoritative chronological field.
- Add a remote solution only when the corresponding local problem is missing. Recheck immediately before writing and never overwrite an existing file.
- Contest directory naming first priority: use the official Universal Cup / QOJ contest title from the contest page or contest URL, matching existing siblings such as `The 5th Universal Cup. Stage 7: Grand Prix of Wuhan`. Do not invent shorthand folder names when the official UCUP or Grand Prix title is available on QOJ.
- Only keep a non-UCUP Chinese or local contest directory name when that name is the contest’s own official title on the QOJ page (for example `乐山大奖赛`).
- When renaming or adding contest directories under `Qingyu Online Judge/`, align with already correctly named siblings. Dedupe only when two folders are the **same contest / same problem set** (same QOJ contest or UCUP stage mirror of that contest)—not merely overlapping titles, same city, or similar years. Merge into the official UCUP/QOJ title folder by moving only missing problem files. On a same-letter filename collision, keep the file already in the official-named folder and drop the duplicate from the old folder; do not pick winners by comparing solution contents or matching personal/team AC source text. If the folders are not the same contest, leave both. After the old folder is drained, delete it.
- When a team account (for example a Universal Cup team) has an accepted submission that the personal account lacks, submit that team source once onto the personal account for the same contest/problem. If the personal account already has an accepted submission for that problem, skip and treat the greatest personal submission ID as authoritative.
- When browser automation must coexist with Cloudflare, use the Cursor built-in browser. Do not bypass or defeat Cloudflare; on a “Just a moment…” or other challenge page, stop that page and skip it instead of repeatedly asking for verification. Ordinary Firefox via desktop accessibility is acceptable only when the task explicitly requires it.
- Keep browser usage bounded: after reading or processing a temporary tab, close it immediately so tabs do not accumulate.
- For hacked submissions, use the links explicitly provided by the judge's system-message page as the authoritative list. Do not infer additional hacked submissions merely from mixed verdict history.
- Start from each linked hacked source and make the smallest correction that preserves the author's naming, formatting, and abstraction style. Do not replace it wholesale with an unrelated accepted solution.
- Never write account names, passwords, cookie values, remember tokens, session IDs, Cloudflare clearance values, or other authentication material into repository files, agent documentation, logs, commits, or final responses. Use temporary profiles and runtime parameters for account-specific state.

### Anti-miss sync checklist (required; do not finish after sampling)

Spot-checking recent personal ACs or “known” contests is insufficient and can miss older team ACs and partially-synced contests (for example Xi'an / contest 4593). Every sync run must follow this contest-complete process:

1. Build the set of contests touched by personal **or** team ACs from user/team submission lists, contest standings, and/or per-contest problem status — **not** from local folder names alone.
2. For each such contest: enumerate every problem with personal AC ∪ team AC (re-enumerate from the OJ; do not trust a prior “already present” list).
3. Diff that AC set against local files under `Qingyu Online Judge/<official contest title>/` and save only missing problems (never overwrite).
4. Diff the team AC set against the personal AC set; queue one personal submit for each team-only AC (skip if personal already has AC; greatest personal submission ID wins).
5. Prefer the official UCUP/QOJ contest title for folders; rename/merge same-contest wrong-name siblings without overwrite (keep-side wins on filename collision; no content/AC matching).
6. Record progress by **contest ID** so a run can resume without re-assuming a contest is done. Prefer updating this AGENTS checklist / noting completed contest IDs in the agent return over inventing large new tooling; a tiny machine-readable checklist is optional only if it clearly prevents misses and contains no secrets.
7. Cloudflare: stop-and-skip that URL; fetch sources from love-qingyu when available; never bypass CF.

A sync is incomplete until every contest in the touched set has been fully enumerated and diffed as above. Do not mark the task finished after only processing recent submissions.

## Chinese Mathematical Tutorial Style

These rules apply to 杨表详细教程.md and similar Chinese mathematical tutorials in this repository.

- Write for an algorithm-competition participant who may be new to the mathematical topic. Connect abstract objects to arrays, coordinates, state transitions, invariants, recurrences, and constructive algorithms when helpful.
- Define every symbol before its first substantive use. Explicitly distinguish shapes, cells, coordinates, tableau entries, labels, random variables, probabilities, and algorithms.
- State genuinely immediate facts directly so the reader does not have to decode an unnecessarily formal derivation. If a step is not evidently rigorous, follow it with a concrete, accessible proof; do not substitute intuition for proof.
- Prefer elementary local, constructive, inductive, or invariant-based proofs over highly abstract proofs when they establish the same claim cleanly.
- Include the prerequisites, properties, and theorems needed by later arguments. State hypotheses, conventions, equality conditions, and the exact scope of each result.
- Make every construction fully explicit: coordinate orientation, index ranges, scan order, reading direction, tie-breaking rules, boundary ownership, initial state, transition rule, and stopping condition.
- For growth diagrams and RSK, always identify where $P$ and $Q$ are recovered, which boundary shape chain is being read, in which direction it is read, and whether a symbol denotes a shape or a filled tableau.
- Use “$...$” for inline mathematics and “$$...$$” for display mathematics. Do not use “\(...\)” or “\[...\]”.
- Do not use ASCII art for Young diagrams or tableaux. Use renderable HTML grids/tables or another proper visual format.
- Do not use the phrases “无歧异”, “歧异”, or “歧义” in tutorial prose. Replace them with the exact convention, direction, condition, or rule that resolves the issue.
- When the user says an explanation is only for the conversation and should not be added to the tutorial, do not modify the tutorial for that explanation.
- Preserve the tutorial's established notation and terminology unless correcting a demonstrated error. After edits, check math delimiters, HTML structure, section numbering, cross-references, and worked examples.
