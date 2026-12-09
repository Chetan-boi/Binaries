import os
import re
import shutil
import subprocess
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parent.parent
CNEW = Path(os.environ.get("CNEW_BIN", ROOT / "build" / "Cnew"))

ANSI = re.compile(r"\x1b\[[0-9;]*m")


def run(*args, cwd):
    """Run Cnew and return (exit code, stdout, stderr) with colours stripped."""
    result = subprocess.run([str(CNEW), *args], cwd=cwd, capture_output=True, text=True)
    return (
        result.returncode,
        ANSI.sub("", result.stdout),
        ANSI.sub("", result.stderr),
    )


@pytest.fixture(autouse=True)
def binary_exists():
    if not CNEW.exists():
        pytest.skip(f"{CNEW} not built; run cmake --build build first")


def test_version_flag(tmp_path):
    code, out, _ = run("--version", cwd=tmp_path)
    assert code == 0
    assert re.search(r"Cnew version \d+\.\d+\.\d+", out)


@pytest.mark.parametrize("flag", ["-h", "--help", "help"])
def test_help_prints_usage(flag, tmp_path):
    code, out, _ = run(flag, cwd=tmp_path)
    assert code == 0
    assert "Usage:" in out
    assert "--version" in out


def test_no_arguments_is_an_error(tmp_path):
    code, out, err = run(cwd=tmp_path)
    assert code == 1
    assert "Missing project name" in err
    assert "Usage:" in out  # help is shown after the error


def test_unknown_option_is_an_error(tmp_path):
    code, _, err = run("--bogus", cwd=tmp_path)
    assert code == 1
    assert "Unknown option '--bogus'" in err
    assert list(tmp_path.iterdir()) == []  # nothing created


def test_creates_project_structure(tmp_path):
    code, out, _ = run("demo", cwd=tmp_path)
    assert code == 0
    assert "created successfully" in out

    project = tmp_path / "demo"
    assert (project / "CMakeLists.txt").is_file()
    assert (project / "src" / "main.cpp").is_file()
    assert (project / "include").is_dir()
    assert (project / "build/.cmake/api/v1/query/codemodel-v2").is_file()


def test_project_name_is_written_into_cmakelists(tmp_path):
    run("demo", cwd=tmp_path)
    cmake = (tmp_path / "demo" / "CMakeLists.txt").read_text()
    assert "project(demo LANGUAGES CXX)" in cmake
    assert "add_executable(demo src/main.cpp)" in cmake
    assert "@NAME@" not in cmake


def test_refuses_existing_folder_and_leaves_it_untouched(tmp_path):
    (tmp_path / "demo").mkdir()
    keep = tmp_path / "demo" / "keep.txt"
    keep.write_text("mine")

    code, _, err = run("demo", cwd=tmp_path)

    assert code == 1
    assert "already exists" in err
    assert keep.read_text() == "mine"
    assert not (tmp_path / "demo" / "CMakeLists.txt").exists()


@pytest.mark.skipif(shutil.which("cmake") is None, reason="cmake not installed")
def test_generated_project_builds_and_runs(tmp_path):
    run("demo", cwd=tmp_path)
    project = tmp_path / "demo"

    subprocess.run(
        ["cmake", "-B", "build"], cwd=project, check=True, capture_output=True
    )
    subprocess.run(
        ["cmake", "--build", "build"], cwd=project, check=True, capture_output=True
    )
    result = subprocess.run(
        [str(project / "build" / "demo")], capture_output=True, text=True
    )

    assert result.returncode == 0
    assert result.stdout.strip() == "Hello World!"
