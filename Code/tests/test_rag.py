import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from rag_engine import RagIndex, detect_c_issues


class RagEngineTest(unittest.TestCase):
    def test_detect_scanf_address_hint(self):
        hints = detect_c_issues('scanf("%d", score);', "requires int *")
        self.assertTrue(any("scanf" in hint for hint in hints))

    def test_index_loads_course_materials(self):
        index = RagIndex(Path(__file__).resolve().parents[2] / "Material")
        stats = index.stats()
        self.assertGreater(stats["documents"], 50)
        self.assertGreater(stats["chunks"], 50)


if __name__ == "__main__":
    unittest.main()
