with Interfaces.C;
with Interfaces.C.Extensions;

package body JP_Ada is
   use Interfaces.C;
   use Interfaces.C.Extensions;

   procedure EGCD
     (A, B : long_long_integer;
      X, Y : out long_long_integer;
      G    : out long_long_integer) is
      X1, Y1 : long_long_integer;
   begin
      if B = 0 then
         X := 1;
         Y := 0;
         G := A;
      else
         EGCD (B, A rem B, X1, Y1, G);
         X := Y1;
         Y := X1 - (A / B) * Y1;
      end if;
   end EGCD;

   function Ceil_Div (A, B : long_long_integer) return long_long_integer is
      Q : long_long_integer := A / B;
      R : long_long_integer := A rem B;
   begin
      if R /= 0 and then ((R > 0 and then B > 0) or else (R < 0 and then B < 0)) then
         return Q + 1;
      end if;
      return Q;
   end Ceil_Div;

   function Floor_Div (A, B : long_long_integer) return long_long_integer is
      Q : long_long_integer := A / B;
      R : long_long_integer := A rem B;
   begin
      if R /= 0 and then ((R > 0 and then B < 0) or else (R < 0 and then B > 0)) then
         return Q - 1;
      end if;
      return Q;
   end Floor_Div;

   function GCD (A, B : unsigned_long_long) return unsigned_long_long is
      X : unsigned_long_long := A;
      Y : unsigned_long_long := B;
      T : unsigned_long_long;
   begin
      while Y /= 0 loop
         T := Y;
         Y := X mod Y;
         X := T;
      end loop;
      return X;
   end GCD;

   function Smallest_Prime_Divisor (N : unsigned_long_long) return unsigned_long_long is
      D : unsigned_long_long := 3;
   begin
      if N <= 1 then
         return 0;
      elsif N mod 2 = 0 then
         return 2;
      end if;

      while D <= N / D loop
         if N mod D = 0 then
            return D;
         end if;
         D := D + 2;
      end loop;
      return N;
   end Smallest_Prime_Divisor;

   function Euler_Totient (N : unsigned_long_long) return unsigned_long_long is
      Result : unsigned_long_long := N;
      Temp   : unsigned_long_long := N;
      P      : unsigned_long_long := 3;
   begin
      if N = 0 then
         return 0;
      end if;

      if Temp mod 2 = 0 then
         Result := Result - Result / 2;
         while Temp mod 2 = 0 loop
            Temp := Temp / 2;
         end loop;
      end if;

      while P <= Temp / P loop
         if Temp mod P = 0 then
            Result := Result - Result / P;
            while Temp mod P = 0 loop
               Temp := Temp / P;
            end loop;
         end if;
         P := P + 2;
      end loop;

      if Temp > 1 then
         Result := Result - Result / Temp;
      end if;

      return Result;
   end Euler_Totient;

   function Solve_Diophantine
     (A, B, C : unsigned_long_long) return Diophantine_Result is
      Res                : Diophantine_Result := (Has_Solution => 0, X => 0, Y => 0);
      AA, BB, CC         : long_long_integer;
      X0, Y0, G          : long_long_integer;
      X, Y               : long_long_integer;
      Step_X, Step_Y     : long_long_integer;
      K_Min, K_Max, K    : long_long_integer;
   begin
      if A = 0 and B = 0 then
         if C = 0 then
            Res.Has_Solution := 1;
         end if;
         return Res;
      elsif A = 0 then
         return Res;
      elsif B = 0 then
         if C mod A = 0 then
            Res.Has_Solution := 1;
            Res.X := C / A;
            Res.Y := 0;
         end if;
         return Res;
      end if;

      AA := long_long_integer (A);
      BB := long_long_integer (B);
      CC := long_long_integer (C);

      EGCD (AA, BB, X0, Y0, G);
      if G < 0 then
         G := -G;
         X0 := -X0;
         Y0 := -Y0;
      end if;

      if CC rem G /= 0 then
         return Res;
      end if;

      X := X0 * (CC / G);
      Y := -Y0 * (CC / G);
      Step_X := BB / G;
      Step_Y := AA / G;

      K_Min := Ceil_Div (-X, Step_X);
      K_Max := Floor_Div (Y, Step_Y);
      if K_Min > K_Max then
         return Res;
      end if;

      K := K_Min;
      X := X + Step_X * K;
      Y := Y - Step_Y * K;

      if X < 0 or else Y < 0 then
         return Res;
      end if;

      Res.Has_Solution := 1;
      Res.X := unsigned_long_long (X);
      Res.Y := unsigned_long_long (Y);
      return Res;
   end Solve_Diophantine;
end JP_Ada;
