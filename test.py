"""Run after building monitor.exe (Windows) or monitor (Linux)."""
from pathlib import Path
import subprocess
import tempfile
import os

exe = Path("monitor.exe" if os.name == "nt" else "monitor").resolve()
def run(path, k=3, ok=True):
    p = subprocess.run([exe, path, str(k)], capture_output=True, encoding="utf-8")
    assert (p.returncode == 0) == ok, (path, p.stdout)
    return p.stdout

base = run("telemetry.txt")
assert "неизвестных кодов 2" in base and "Инцидентов: 0" in base
assert "   15.00" in base and "среднее=47.580" in base
assert "t=6 type=1 Q_DBS=6.00%" in run("growth.txt")
assert "Инцидентов: 0" in run("growth.txt", 8)
run("growth.txt", 0, False)
with tempfile.TemporaryDirectory() as directory:
    path = Path(directory) / "data.txt"
    path.write_text("")
    run(path, ok=False)
    path.write_text("DBS,1,0,DBS,2,2,DBS,2,3,DBS,9,bad,DBS")
    out = run(path, 1)
    assert "ошибок 2 | повторов 1" in out and "пропуск или ошибка расчёта" in out
    path.write_text(Path("growth.txt").read_text().replace("IOP,6,108","IOP,6,104"))
    assert "Инцидентов: 0" in run(path)
    path.write_text(Path("growth.txt").read_text().replace("DBS,3,100,",""))
    assert "Инцидентов: 0" in run(path)
print("OK")
