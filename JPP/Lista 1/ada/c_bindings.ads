with Interfaces.C;
with Interfaces.C.Extensions;
with JP_Ada;

package C_Bindings is
   use Interfaces.C;
   use Interfaces.C.Extensions;

   function C_GCD (A, B : unsigned_long_long) return unsigned_long_long
   with Import        => True,
        Convention    => C,
        External_Name => "jp_gcd";

   function C_SPD (N : unsigned_long_long) return unsigned_long_long
   with Import        => True,
        Convention    => C,
        External_Name => "jp_smallest_prime_divisor";

   function C_Phi (N : unsigned_long_long) return unsigned_long_long
   with Import        => True,
        Convention    => C,
        External_Name => "jp_euler_totient";

   function C_Dio (A, B, C : unsigned_long_long) return JP_Ada.Diophantine_Result
   with Import        => True,
        Convention    => C,
        External_Name => "jp_solve_diophantine";
end C_Bindings;
