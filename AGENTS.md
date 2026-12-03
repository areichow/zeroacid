# ZeroAcid contributor instructions

These instructions apply to Imp and anyone planning, implementing, or reviewing work in this repository.


## Commit each completed change

- Begin with `git status --short --branch`. Preserve existing work, including untracked files. When a file contains unrelated edits, otage only your changes with `git add -p -- <path>`.
- [ ] For every implementation or documentation task, commit each coherent, verified change as you finish it. Include the tests, documentation, and build updates that belong to that change. Split independently reviewable changes into separate commits.
- Stage files by explicit path. Review the staged diff and its file list before committing. Keep local reference checkouts, session transcripts, and unrelated files out of the commit.

```sh
git add -- <changed-path> [<another-changed-path> ...]
git diff --cached --check
git diff --cached
git ci -m "<brief description of the change>"
```

`git ci` is the project's preferred spelling for `git commit`. If a fresh checkout lacks that alias, use `git -c alias.ci=commit ci -m "<brief description of the change>"`.

- Check `git status --short --branch` after committing. In the handoff, give the commit hashes and subjects, checks run, and any verification still requiring a physical Zero. If a commit fails, resolve the failure or report the specific blocker.
- Keep commits local unless the user requests a push or publication.

## Planning and review handoffs

Every implementation or fix prompt for Imp or a future worker must explicitly say to verify each coherent change, stage its changed paths with `git add --`, commit it with `git ci -m "<brief change comment>"`, and report the commit hashes. Include this instruction even when the recipient has access to this file.

Planning and review tasks that produce only a chat response require no commit. When the user requests a repository artifact, commit the artifact.
