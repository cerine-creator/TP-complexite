from pathlib import Path
import numpy as np

# Exact 13 sizes from the board:
# Top:    10^3, 5*10^4, 10^5, 2*10^5, 4*10^5, 8*10^5, 32*10^6, 64*10^6
# Bottom: 128*10^6, 256*10^6, 512*10^6, 1024*10^6, 2048*10^6
SIZES = [
    ("1e3", 10**3),
    ("5e4", 5 * 10**4),
    ("1e5", 10**5),
    ("2e5", 2 * 10**5),
    ("4e5", 4 * 10**5),
    ("8e5", 8 * 10**5),
    ("32e6", 32 * 10**6),
    ("64e6", 64 * 10**6),
    ("128e6", 128 * 10**6),
    ("256e6", 256 * 10**6),
    ("512e6", 512 * 10**6),
    ("1024e6", 1024 * 10**6),
    ("2048e6", 2048 * 10**6),
]

ORDERS = ["croissant", "decroissant", "aleatoire"]
CHUNK_SIZE = 2_000_000


def setup_directories(root_dir: Path) -> dict[str, Path]:
    folders = {}
    for order in ORDERS:
        folder = root_dir / order
        folder.mkdir(parents=True, exist_ok=True)
        folders[order] = folder
    return folders


def generate_file(file_path: Path, order: str, n: int, rng: np.random.Generator) -> None:
    with file_path.open("w", encoding="utf-8") as f:
        for start in range(0, n, CHUNK_SIZE):
            end = min(start + CHUNK_SIZE, n)
            count = end - start

            if order == "croissant":
                chunk = np.arange(start, end, dtype=np.int64)
            elif order == "decroissant":
                high = n - 1 - start
                low = max(-1, n - 1 - end)
                chunk = np.arange(high, low, -1, dtype=np.int64)
            elif order == "aleatoire":
                chunk = rng.integers(0, n, size=count, dtype=np.int64)
            else:
                raise ValueError(f"Unknown order: {order}")

            f.write("\n".join(map(str, chunk)) + "\n")


def main() -> None:
    base_dir = Path("datasets")
    folders = setup_directories(base_dir)
    rng = np.random.default_rng(seed=42)

    for label, n in SIZES:
        print(f"\n--- Processing size n = {n:,} ({label}) ---")
        for order in ORDERS:
            file_name = f"array_{label}_{n}.txt"
            file_path = folders[order] / file_name
            print(f"Generating [{order}] -> {file_path} ...", flush=True)
            generate_file(file_path, order, n, rng)

    print("\nAll files successfully generated!")


if __name__ == "__main__":
    main()
