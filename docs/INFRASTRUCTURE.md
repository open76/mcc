# MCC Infrastructure Map

MCC keeps project infrastructure in explicit directories:

- `.github/workflows`: hosted CI entry points.
- `ci/scripts`: local and hosted release-quality checks.
- `ci/config`: CI knobs that should be versioned with the compiler.
- `tools`: developer utilities that are useful outside CI.
- `docs`: architecture, testing, release and standards notes.

The CI scripts are deliberately boring. A compiler should be easy to build from a
fresh checkout, easy to test offline and easy to package without hidden services.


## Repository policy files

MCC 1.0.0 includes GitHub-ready policy and collaboration files:

- `CODE_OF_CONDUCT.md`
- `CONTRIBUTIONS.md` / `CONTRIBUTING.md`
- `SECURITY.md`
- `SUPPORT.md`
- `GOVERNANCE.md`
- `MAINTAINERS.md`
- `CHANGELOG.md`
- `.github/ISSUE_TEMPLATE/`
- `.github/PULL_REQUEST_TEMPLATE.md`
- `.github/dependabot.yml`
- `.github/CODEOWNERS`
