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
      [0] float64 suuum
    )
    call class [mscorlib]System.Threading.Thread [mscorlib]System.Threading.Thread::get_CurrentThread()
    call class [mscorlib]System.Globalization.CultureInfo [mscorlib]System.Globalization.CultureInfo::get_InvariantCulture()
    callvirt instance void [mscorlib]System.Threading.Thread::set_CurrentCulture(class [mscorlib]System.Globalization.CultureInfo)
    ldloca suuum
    ldc.i4 2
    conv.r8
    ldc.i4 3
    conv.r8
    ldc.i4 3
    conv.r8
    call float64 [mscorlib]System.Math::Pow(float64, float64)
    conv.i4
    conv.r8
    call float64 [mscorlib]System.Math::Pow(float64, float64)
    conv.i4
    conv.r8
    stind.r8
    ldloc suuum
    call void [mscorlib]System.Console::WriteLine(float64)
    ret
  } // end of method Program::Main

} // end of class Program
