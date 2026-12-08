// Referenced Assemblies
.assembly extern mscorlib
{
  .publickeytoken = (B7 7A 5C 56 19 34 E0 89 )
  .ver 4:0:0:0
}

// Our assembly
.assembly program
{
  .hash algorithm 0x00008004
  .ver 0:0:0:0
}

.module program.exe

.class private auto ansi beforefieldinit Program
       extends [mscorlib]System.Object
{
  .method private hidebysig static void Main() cil managed
  {
    .entrypoint
    .maxstack 64
    .locals init (
      [0] string name,
      [1] int32 n,
      [2] int32 sum,
      [3] int32 i,
      [4] int32 __forEnd,
      [5] float64 power
    )
    call class [mscorlib]System.Threading.Thread [mscorlib]System.Threading.Thread::get_CurrentThread()
    call class [mscorlib]System.Globalization.CultureInfo [mscorlib]System.Globalization.CultureInfo::get_InvariantCulture()
    callvirt instance void [mscorlib]System.Threading.Thread::set_CurrentCulture(class [mscorlib]System.Globalization.CultureInfo)
    ldloca name
    ldstr "Nif"
    stind.ref
    ldloca n
    ldc.i4 0
    stind.i4
    ldloca sum
    ldc.i4 0
    stind.i4
    ldstr "Hello, "
    ldloc name
    call string [mscorlib]System.String::Concat(string, string)
    ldstr "! Enter n:"
    call string [mscorlib]System.String::Concat(string, string)
    call void [mscorlib]System.Console::WriteLine(string)
    ldloca n
    call string [mscorlib]System.Console::ReadLine()
    call int32 [mscorlib]System.Convert::ToInt32(string)
    stind.i4
    ldloc n
    ldc.i4 0
    cgt
    ldc.i4.0
    ceq
    brfalse m1
    ldstr "n must be positive"
    call void [mscorlib]System.Console::WriteLine(string)
    br m2
  m1:
    ldloca i
    ldc.i4 1
    stind.i4
    ldloca __forEnd
    ldloc n
    stind.i4
  m3:
    ldloc i
    ldloc __forEnd
    cgt
    ldc.i4.0
    ceq
    brfalse m5
    ldloca sum
    ldloc sum
    ldloc i
    call int32 Program::'<Main>square'(int32)
    add
    stind.i4
  m4:
    ldloca i
    ldloc i
    ldc.i4 1
    add
    stind.i4
    br m3
  m5:
    ldstr "Sum of squares:"
    call void [mscorlib]System.Console::WriteLine(string)
    ldloc sum
    call void [mscorlib]System.Console::WriteLine(int32)
  m2:
    ldloca power
    ldc.i4 2
    conv.r8
    ldc.i4 3
    conv.r8
    ldc.i4 2
    conv.r8
    call float64 [mscorlib]System.Math::Pow(float64, float64)
    call float64 [mscorlib]System.Math::Pow(float64, float64)
    stind.r8
    ldloc power
    call void [mscorlib]System.Console::WriteLine(float64)
    ret
  } // end of method Program::Main

  .method assembly hidebysig static int32
          '<Main>square'(int32 x) cil managed
  {
    .maxstack 64
    ldarg x
    conv.r8
    ldc.i4 2
    conv.r8
    call float64 [mscorlib]System.Math::Pow(float64, float64)
    conv.i4
    ret
  } // end of method Program::'<Main>square'

} // end of class Program
