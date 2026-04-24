with Ada.Text_IO;               use Ada.Text_IO;
with Interfaces.C.Extensions;   use Interfaces.C.Extensions;
with JP_Ada;                    use JP_Ada;
with C_Bindings;
with Go_Bindings;

procedure Test_Ada is
   procedure Print_Result (Label : String; R : Diophantine_Result) is
   begin
      if R.Has_Solution = 1 then
         Put_Line (Label & " -> solution: x=" & unsigned_long_long'Image (R.X) &
                     " y=" & unsigned_long_long'Image (R.Y));
      else
         Put_Line (Label & " -> no solution in naturals");
      end if;
   end Print_Result;
begin
   Put_Line ("=== TEST ADA PROGRAM ===");
   New_Line;

   Put_Line ("gcd(48,18): Ada=" & unsigned_long_long'Image (GCD (48,18)) &
               " C=" & unsigned_long_long'Image (C_Bindings.C_GCD (48,18)) &
               " Go=" & unsigned_long_long'Image (Go_Bindings.Go_GCD (48,18)));

   Put_Line ("spd(91): Ada=" & unsigned_long_long'Image (Smallest_Prime_Divisor (91)) &
               " C=" & unsigned_long_long'Image (C_Bindings.C_SPD (91)) &
               " Go=" & unsigned_long_long'Image (Go_Bindings.Go_SPD (91)));

   Put_Line ("phi(36): Ada=" & unsigned_long_long'Image (Euler_Totient (36)) &
               " C=" & unsigned_long_long'Image (C_Bindings.C_Phi (36)) &
               " Go=" & unsigned_long_long'Image (Go_Bindings.Go_Phi (36)));

   Print_Result ("Ada", Solve_Diophantine (7, 5, 1));
   Print_Result ("C  ", C_Bindings.C_Dio (7, 5, 1));
   Print_Result ("Go ", Go_Bindings.Go_Dio (7, 5, 1));
end Test_Ada;
