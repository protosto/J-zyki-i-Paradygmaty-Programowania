with Interfaces.C;
with Interfaces.C.Extensions;
with JP_Ada;

package Go_Bindings is
   use Interfaces.C;
   use Interfaces.C.Extensions;

   function Go_GCD (A, B : unsigned_long_long) return unsigned_long_long
   with Import        => True,
        Convention    => C,
        External_Name => "go_gcd";

   function Go_SPD (N : unsigned_long_long) return unsigned_long_long
   with Import        => True,
        Convention    => C,
        External_Name => "go_smallest_prime_divisor";

   function Go_Phi (N : unsigned_long_long) return unsigned_long_long
   with Import        => True,
        Convention    => C,
        External_Name => "go_euler_totient";

   function Go_Dio (A, B, C : unsigned_long_long) return JP_Ada.Diophantine_Result
   with Import        => True,
        Convention    => C,
        External_Name => "go_solve_diophantine";
end Go_Bindings;
