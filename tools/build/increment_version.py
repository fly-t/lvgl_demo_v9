import re
from pathlib import Path

# vscode esp插件 增量编译递增版本号
""" 上两级目录的version.txt """
version_file = Path(__file__).resolve().parents[2] / "version.txt"

current = version_file.read_text(encoding="utf-8").strip()
match = re.fullmatch(r"(.*\.)(\d+)", current)
if not match:
    raise SystemExit("version.txt must use a dotted version such as 1.0.1")

next_version = f"{match.group(1)}{int(match.group(2)) + 1}"
version_file.write_text(f"{next_version}\n", encoding="utf-8")
print(f"Project version: {current} -> {next_version}")
