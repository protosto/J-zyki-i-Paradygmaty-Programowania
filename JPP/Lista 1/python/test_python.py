import ctypes
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build"

class DiophantineResult(ctypes.Structure):
    _fields_ = [
        ("has_solution", ctypes.c_int),
        ("x", ctypes.c_uint64),
        ("y", ctypes.c_uint64),
    ]

def load_library(path: Path):
    lib = ctypes.CDLL(str(path))
    lib.jp_gcd.argtypes = [ctypes.c_uint64, ctypes.c_uint64]
    lib.jp_gcd.restype = ctypes.c_uint64
    lib.jp_smallest_prime_divisor.argtypes = [ctypes.c_uint64]
    lib.jp_smallest_prime_divisor.restype = ctypes.c_uint64
    lib.jp_euler_totient.argtypes = [ctypes.c_uint64]
    lib.jp_euler_totient.restype = ctypes.c_uint64
    lib.jp_solve_diophantine.argtypes = [ctypes.c_uint64, ctypes.c_uint64, ctypes.c_uint64]
    lib.jp_solve_diophantine.restype = DiophantineResult
    return lib

def load_foreign_library(path: Path, prefix: str):
    lib = ctypes.CDLL(str(path))
    getattr(lib, f"{prefix}_gcd").argtypes = [ctypes.c_uint64, ctypes.c_uint64]
    getattr(lib, f"{prefix}_gcd").restype = ctypes.c_uint64
    getattr(lib, f"{prefix}_smallest_prime_divisor").argtypes = [ctypes.c_uint64]
    getattr(lib, f"{prefix}_smallest_prime_divisor").restype = ctypes.c_uint64
    getattr(lib, f"{prefix}_euler_totient").argtypes = [ctypes.c_uint64]
    getattr(lib, f"{prefix}_euler_totient").restype = ctypes.c_uint64
    getattr(lib, f"{prefix}_solve_diophantine").argtypes = [ctypes.c_uint64, ctypes.c_uint64, ctypes.c_uint64]
    getattr(lib, f"{prefix}_solve_diophantine").restype = DiophantineResult
    return lib

def main():
    c_lib = load_library(BUILD / "libjp_c.so")
    ada_lib = load_foreign_library(BUILD / "libjp_ada.so", "ada")
    go_lib = load_foreign_library(BUILD / "libjp_go.so", "go")

    print("=== TEST PYTHON PROGRAM ===")
    print(f"gcd(48,18): C={c_lib.jp_gcd(48,18)} Ada={ada_lib.ada_gcd(48,18)} Go={go_lib.go_gcd(48,18)}")
    print(f"spd(91): C={c_lib.jp_smallest_prime_divisor(91)} Ada={ada_lib.ada_smallest_prime_divisor(91)} Go={go_lib.go_smallest_prime_divisor(91)}")
    print(f"phi(36): C={c_lib.jp_euler_totient(36)} Ada={ada_lib.ada_euler_totient(36)} Go={go_lib.go_euler_totient(36)}")

    for name, fn in [
        ("C", c_lib.jp_solve_diophantine),
        ("Ada", ada_lib.ada_solve_diophantine),
        ("Go", go_lib.go_solve_diophantine),
    ]:
        r = fn(7, 5, 1)
        print(f"{name}: dio(7,5,1) => has_solution={r.has_solution}, x={r.x}, y={r.y}")

if __name__ == "__main__":
    main()
