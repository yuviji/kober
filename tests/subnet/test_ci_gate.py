"""The ci-ok aggregate must wait on every other job, or a failing job slips through it."""

from pathlib import Path

import yaml

CI = Path(__file__).resolve().parents[2] / ".github" / "workflows" / "ci.yml"


def test_ci_ok_needs_every_other_job():
    jobs = yaml.safe_load(CI.read_text())["jobs"]
    assert set(jobs["ci-ok"]["needs"]) == set(jobs) - {"ci-ok"}


def test_dev_image_has_no_bash_logout():
    """`bash -lc 'set -e; exit 0'` returns 1 in Debian's image because ~/.bash_logout fails under errexit."""
    dockerfile = (CI.parents[2] / "scripts" / "dev" / "Dockerfile").read_text()
    assert "rm -f /home/dev/.bash_logout" in dockerfile
