import unittest
from ablate_grpo_endl import cleanup_endl


class EndlAblationTests(unittest.TestCase):
    def test_preserving_newlines_and_removing_flush_are_distinct_arms(self):
        source = 'if (a) std::cout << 1 << std::endl; else cout << 2 << endl;'
        self.assertEqual(cleanup_endl(source), 'if (a) std::cout << 1; else cout << 2;')
        self.assertEqual(cleanup_endl(source, True), "if (a) std::cout << 1 << '\\n'; else cout << 2 << '\\n';")
        self.assertIn('else', cleanup_endl(source))
        with self.assertRaises(ValueError):
            cleanup_endl('std::cout << 1;')


if __name__ == '__main__':
    unittest.main()
