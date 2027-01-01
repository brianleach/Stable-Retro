import json
import os
import subprocess
import sys
from pathlib import Path

import numpy as np
import pytest

import stable_retro as retro

ROOT = Path(__file__).resolve().parents[2]


@pytest.fixture(scope="module")
def rotation_core(tmp_path_factory):
    """Load a tiny core, built with the host C compiler, in place of FBNeo."""
    if sys.platform == "win32":
        pytest.skip("requires a Unix C compiler")
    if not Path(retro.core_path(), "fbneo.json").exists():
        pytest.skip("requires a build with FBNeo, which macOS does not have")
    lib = tmp_path_factory.mktemp("core").resolve() / "rotation"
    subprocess.run(
        [
            "cc",
            "-shared",
            "-fPIC",
            f"-I{ROOT / 'src'}",
            str(Path(__file__).with_name("rotation_core.c")),
            "-o",
            f"{lib}_libretro.{retro.data.EXT}",
        ],
        check=True,
    )
    info = retro.get_system_info("FBNeo")
    relative_lib = os.path.relpath(lib, os.path.realpath(retro.core_path()))
    retro.RetroEmulator.load_core_info(
        json.dumps({"FBNeo": {**info, "lib": relative_lib}}),
    )
    yield
    retro.RetroEmulator.load_core_info(json.dumps({"FBNeo": info}))


@pytest.mark.parametrize("rotation", [0, 1, 2, 3])
def test_core_rotation_is_counter_clockwise(
    rotation_core,
    monkeypatch,
    tmp_path,
    rotation,
):
    rom = tmp_path / "game.zip"
    rom.write_bytes(bytes([rotation]))
    (tmp_path / "data.json").write_text('{"info": {}}')
    (tmp_path / "scenario.json").write_text("{}")
    monkeypatch.setattr(
        retro.data,
        "get_file_path",
        lambda game, file, *args, **kwargs: str(tmp_path / file),
    )
    monkeypatch.setattr(
        retro.data,
        "get_romfile_path",
        lambda *args, **kwargs: str(rom),
    )

    frame = np.arange(6, dtype=np.uint8).reshape(2, 3, 1).repeat(3, axis=2)
    expected = np.rot90(frame, rotation)
    with retro.make("game", state=retro.State.NONE, render_mode="rgb_array") as env:
        obs, _ = env.reset()
        assert env.observation_space.shape == expected.shape
        np.testing.assert_array_equal(obs, expected)
        np.testing.assert_array_equal(env.render(), expected)
