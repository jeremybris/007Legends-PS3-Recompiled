"""python tools/replay.py FRAME.tmxf OUT [MORE...]: draws a recorded frame (F9, build/report) without the game. MORE: --passes, --draws A:B, --only N, --program N (tests/gpu/replay.cpp of the kit)"""
import importlib.util, os, subprocess, sys
from pathlib import Path
K = (Path(__file__).resolve().parent.parent / (Path(__file__).resolve().parent.parent / 'kit.txt').read_text().strip()).resolve(); frame, out, more = sys.argv[1], sys.argv[2], sys.argv[3:]; Path(out).mkdir(parents=True, exist_ok=True)
sys.path.insert(0, str(K / 'tests/gpu')); sys.argv = ['run.py']; s = importlib.util.spec_from_file_location('gpu_run', K / 'tests/gpu/run.py'); m = importlib.util.module_from_spec(s); s.loader.exec_module(m); m.build(['replay'])
sys.exit(subprocess.run([sys.executable, str(K / 'tools/run_queue.py'), str(Path(m.O / 'replay.exe').resolve()), '--quiet', '--out', out, '--shaders', str(m.O / 'store'), *more, frame], env=m.ENV).returncode)
