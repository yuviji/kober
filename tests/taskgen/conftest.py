import pytest

from kober.taskgen.pipeline import Generator


@pytest.fixture(scope="session")
def gen():
    g = Generator()
    yield g
    g.close()
