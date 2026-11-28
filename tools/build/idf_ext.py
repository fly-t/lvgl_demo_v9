import re
from pathlib import Path

# idf.py命令行编译 增量编译递增版本号(vscode 编译工具不会触发)
# 不在项目根目录下请修改 IDF_EXTRA_ACTIONS_PATH 变量 推荐放到项目根目录
def action_extensions(base_actions, project_path):
    version_file = Path(project_path) / "version.txt"

    def increment_version_before_build(ctx, global_args, tasks):
        task_names = set()
        for task in tasks:
            task_names.add(task.name)
            task_names.update(task.aliases or [])
        if not {"all", "build"}.intersection(task_names):
            return

        current = version_file.read_text(encoding="utf-8").strip()
        match = re.fullmatch(r"(.*\.)(\d+)", current)
        if not match:
            raise ValueError("version.txt must use a dotted version such as 1.0.1")

        next_version = f"{match.group(1)}{int(match.group(2)) + 1}"
        version_file.write_text(f"{next_version}\n", encoding="utf-8")
        print(f"Project version: {current} -> {next_version}")

    return {"version": 1, "global_action_callbacks": [increment_version_before_build]}
