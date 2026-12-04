from pathlib import Path

_work = Path(__file__).resolve().parent
_repo = _work.parents[2]
ARTIFACTS = _repo.parent / "Output" / _repo.name / _work.relative_to(_repo)
