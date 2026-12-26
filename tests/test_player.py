"""使用终端输入验证音乐播放器。参数为可执行文件和可选的终端编码。"""
from pathlib import Path
import subprocess
import sys
import unittest

player = Path(sys.argv[1]).resolve()
encoding = sys.argv[2] if len(sys.argv) > 2 else "utf-8"


def run_player(*lines):
    result = subprocess.run(
        [str(player)], input="\n".join(lines) + "\n", encoding=encoding,
        capture_output=True, timeout=5, check=True
    )
    return result.stdout


class MusicPlayerTest(unittest.TestCase):
    def test_empty(self):
        output = run_player("3", "4", "5", "2", "4", "1", "不存在", "0", "0")
        for message in ["播放历史为空", "播放队列为空", "歌曲列表为空", "无需打乱", "未找到歌曲"]:
            self.assertIn(message, output)

    def test_edit_find_sort_delete(self):
        output = run_player(
            "1", "1", "B", "歌手乙", "夏天", "1", "A", "歌手甲", "冬天",
            "3", "B", "B Side", "", "春天", "4", "B Side", "6",
            "2", "A", "2", "不存在", "2", "B Side", "5", "0", "0")
        self.assertIn("1 | B Side | 歌手乙 | 春天", output)
        self.assertIn("1 | A | 歌手甲 | 冬天\n   2 | B Side | 歌手乙 | 春天", output)
        self.assertEqual(output.count("删除成功"), 2)
        self.assertIn("未找到歌曲", output)
        self.assertIn("歌曲列表为空", output)

    def test_queue_and_history(self):
        output = run_player(
            "1", "1", "A", "甲", "一", "1", "B", "乙", "二", "0",
            "2", "1", "A", "1", "B", "2", "0", "4", "4", "4", "3", "3", "0")
        self.assertLess(output.index("正在播放：《A》"), output.index("正在播放：《B》"))
        self.assertIn("播放队列为空", output)
        self.assertEqual(output.count("1 | B | 乙 | 二\n   2 | A | 甲 | 一"), 2)

    def test_random_does_not_consume_queue(self):
        output = run_player("1", "1", "山谷", "小林", "晨光", "0",
                            "2", "1", "山谷", "0", "5", "4", "3", "0")
        self.assertEqual(output.count("正在播放：《山谷》"), 2)
        self.assertIn("播放历史（共 2 首", output)

    def test_shuffle_clear_reuse(self):
        output = run_player(
            "1", "1", "A", "甲", "一", "1", "B", "乙", "二", "0",
            "2", "1", "A", "1", "B", "1", "A", "4", "2", "3", "2", "1", "B",
            "0", "4", "0")
        self.assertIn("已随机打乱", output)
        self.assertEqual(output.count("| A | 甲 | 一"), 2)
        self.assertEqual(output.count("| B | 乙 | 二"), 1)
        self.assertIn("播放队列为空", output)
        self.assertIn("正在播放：《B》", output)

    def test_invalid_and_long_input(self):
        name = "X" * 99
        output = run_player("1x", "1", "1", " ", name + "X", name, "甲", "专辑", "5", "0", "0")
        for message in ["无效的选择", "内容不能为空", "输入过长", "1 | " + name + " | 甲 | 专辑"]:
            self.assertIn(message, output)

    def test_interrupted_input(self):
        output = run_player("1", "1", "未录完")
        self.assertNotIn("已添加", output)
        self.assertIn("再见", output)


if __name__ == "__main__":
    unittest.main(argv=[sys.argv[0]], verbosity=2)
