from __future__ import annotations

import pytest

from kober.checker import toolchain as tc


@pytest.fixture(scope="session", autouse=True)
def pinned_toolchain():
    """Fetch (or reuse) the sha256-verified toolchain once per test session."""
    return tc.root_dir()
