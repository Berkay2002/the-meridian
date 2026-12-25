import unittest
from unittest.mock import patch
from types import SimpleNamespace
import numpy as np
from delivery import check_sync, local_jumps, RATE


class PictureMotion(unittest.TestCase):
    def test_isolated_jump_in_slow_drift(self):
        changes = np.linspace(.25, 16., 600)
        changes[95] *= 3.
        self.assertEqual(local_jumps(changes), [dict(frame=96, ratio=3.)])

    def test_grain_and_gradual_acceleration(self):
        changes = np.linspace(.04, 30., 600)
        changes[1] = .83
        self.assertEqual(local_jumps(changes), [])


class PremixedStems(unittest.TestCase):
    def test_exact_print_and_existing_file(self):
        from pathlib import Path
        import tempfile
        from redub import reuse_stems
        with tempfile.TemporaryDirectory() as work:
            folder = Path(work)
            dest = folder / 'screening'
            dest.mkdir()
            for stem in ('mix.wav', 'music.wav', 'effects.wav'):
                (folder / stem).write_bytes(stem.encode() * 5000)
            reuse_stems(folder, dest)
            for original in folder.glob('*.wav'):
                self.assertEqual(original.read_bytes(), (dest / original.name).read_bytes())
            with self.assertRaises(FileExistsError):
                reuse_stems(folder, dest)


class EncodedSound(unittest.TestCase):
    def setUp(self):
        rng = np.random.default_rng(9482)
        self.mix = rng.normal(0, .1, (8 * RATE, 2)).astype("<f4")

    def compare(self, decoded):
        with patch("delivery.readwav", return_value=self.mix), \
                patch("delivery.run", return_value=SimpleNamespace(stdout=decoded.tobytes())):
            return check_sync("screening.mp4", "mix.wav")

    def test_padding(self):
        result = self.compare(np.pad(self.mix, ((0, 512), (0, 0))))
        self.assertEqual(result["tail_padding_samples"], 512)
        self.assertEqual(result["max_abs_lag_samples"], 0)
        self.assertEqual(result["windows_per_channel"], 2)

    def test_late_channel(self):
        shifted = self.mix.copy()
        shifted[4*RATE:, 1] = self.mix[4*RATE-7:-7, 1]
        with self.assertRaisesRegex(ValueError, "4s channel 1, lag 7"):
            self.compare(shifted)

    def test_missing_tail(self):
        with self.assertRaisesRegex(ValueError, "length"):
            self.compare(self.mix[:-1])

    def test_swapped_channels(self):
        with self.assertRaisesRegex(ValueError, "mismatch"):
            self.compare(self.mix[:, ::-1])


if __name__ == "__main__":
    unittest.main()
