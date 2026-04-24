with Interfaces.C;
with Interfaces.C.Extensions;

package JP_Ada is
   use Interfaces.C;
   use Interfaces.C.Extensions;

   type Diophantine_Result is record
      Has_Solution : int;
      X            : unsigned_long_long;
      Y            : unsigned_long_long;
   end record
   with Convention => C;

   function GCD (A, B : unsigned_long_long) return unsigned_long_long
   with Export        => True,
        Convention    => C,
        External_Name => "ada_gcd";

   function Smallest_Prime_Divisor (N : unsigned_long_long) return unsigned_long_long
   with Export        => True,
        Convention    => C,
        External_Name => "ada_smallest_prime_divisor";

   function Euler_Totient (N : unsigned_long_long) return unsigned_long_long
   with Export        => True,
        Convention    => C,
        External_Name => "ada_euler_totient";

   function Solve_Diophantine
     (A, B, C : unsigned_long_long) return Diophantine_Result
   with Export        => True,
        Convention    => C,
        External_Name => "ada_solve_diophantine";
end JP_Ada;
