# Daily workflow
1. Learn the scheduled topic and write a short explanation in your own words.
2. Attempt two problems independently, then use hints if stuck. Record assistance.
3. Run tests and write complexity, edge cases and one mistake.
4. Update PROGRESS.md; review `git status` and `git diff`.
5. Stage only intended files, commit once with a descriptive message, push.

```bash
git status --short
git remote -v
git add 01_Python 02_DSA 05_Machine_Learning 10_Notes README.md
git diff --cached --stat
git diff --cached
git commit -m "docs: organize academy foundations and day 01 practice"
git push
```
Check the remote points to the intended learning repo before pushing. Never stage credentials, personal datasets, virtual environments or generated binaries. Existing unrelated files must be preserved. If no upstream is set, inspect `git branch --show-current` and use `git push -u origin <branch>` with your actual branch.

Busy day: do one genuine revision or small test improvement, log it and commit; if unable, record a missed day and resume. Do not automate fake commits or LeetCode submissions. Automation may remind, run tests or check formatting, not impersonate learning.

Daily notes template: objectives → definition → syntax → example → diagram → practice → tests → viva → doubts → revision dates. Use relative links. Keep solutions separate from attempts when possible.
