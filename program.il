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

.class public sequential ansi sealed beforefieldinit Point
       extends [mscorlib]System.ValueType
{
  .field public float64 x
  .field public float64 y
} // end of struct Point

.class private auto ansi beforefieldinit Program
       extends [mscorlib]System.Object
{
  .field private static float64 PI
  .field private static int32 MAX_POINTS

  .method private hidebysig static void Main() cil managed
  {
    .entrypoint
    .maxstack 64
    .locals init (
      [0] valuetype Point origin,
      [1] valuetype Point target,
      [2] float64 dist,
      [3] int32[] numbers,
      [4] int32 i,
      [5] int32 __forEnd,
      [6] int32 idx,
      [7] int32 userInput
    )
    call class [mscorlib]System.Threading.Thread [mscorlib]System.Threading.Thread::get_CurrentThread()
    call class [mscorlib]System.Globalization.CultureInfo [mscorlib]System.Globalization.CultureInfo::get_InvariantCulture()
    callvirt instance void [mscorlib]System.Threading.Thread::set_CurrentCulture(class [mscorlib]System.Globalization.CultureInfo)
    ldsflda float64 Program::PI
    ldc.r8 3.14159
    stind.r8
    ldsflda int32 Program::MAX_POINTS
    ldc.i4 100
    stind.i4
    ldloca origin
    ldflda float64 Point::x
    ldc.r8 10.5
    stind.r8
    ldloca origin
    ldflda float64 Point::y
    ldc.r8 20.5
    stind.r8
    ldloca origin
    call void Program::'<Main>resetPoint'(valuetype Point&)
    ldloca target
    ldflda float64 Point::x
    ldc.r8 3.0
    stind.r8
    ldloca target
    ldflda float64 Point::y
    ldc.r8 4.0
    stind.r8
    ldloca dist
    ldloc origin
    ldloc target
    call float64 Program::'<Main>distanceSquared'(valuetype Point, valuetype Point)
    stind.r8
    ldloca numbers
    ldc.i4 1024
    newarr [mscorlib]System.Int32
    stind.ref
    ldloca i
    ldc.i4 0
    stind.i4
    ldloca __forEnd
    ldc.i4 5
    stind.i4
  m3:
    ldloc i
    ldloc __forEnd
    cgt
    ldc.i4.0
    ceq
    brfalse m5
    ldloca numbers
    ldind.ref
    ldloc i
    ldelema [mscorlib]System.Int32
    ldloc i
    call int32 Program::'<Main>factorial'(int32)
    stind.i4
  m4:
    ldloca i
    ldloc i
    ldc.i4 1
    add
    stind.i4
    br m3
  m5:
    ldloca idx
    ldc.i4 0
    stind.i4
  m6:
    ldloc idx
    ldc.i4 5
    clt
    brfalse m7
    ldloc numbers
    ldloc idx
    ldelem.i4
    ldc.i4 10
    cgt
    brfalse m8
    ldloc numbers
    ldloc idx
    ldelem.i4
    call void [mscorlib]System.Console::WriteLine(int32)
  m8:
    ldloca idx
    ldloc idx
    ldc.i4 1
    add
    stind.i4
    br m6
  m7:
    ldloca userInput
    ldc.i4 0
    stind.i4
    ldloca userInput
    call string [mscorlib]System.Console::ReadLine()
    call int32 [mscorlib]System.Convert::ToInt32(string)
    stind.i4
    ldloc origin
    ldfld float64 Point::x
    call void [mscorlib]System.Console::WriteLine(float64)
    ldloc origin
    ldfld float64 Point::y
    call void [mscorlib]System.Console::WriteLine(float64)
    ldloc dist
    call void [mscorlib]System.Console::WriteLine(float64)
    ldloc userInput
    call void [mscorlib]System.Console::WriteLine(int32)
    ret
  } // end of method Program::Main

  .method assembly hidebysig static void
          '<Main>resetPoint'(valuetype Point& p) cil managed
  {
    .maxstack 64
    ldarg p
    ldflda float64 Point::x
    ldc.r8 0.0
    stind.r8
    ldarg p
    ldflda float64 Point::y
    ldc.r8 0.0
    stind.r8
    ret
  } // end of method Program::'<Main>resetPoint'

  .method assembly hidebysig static float64
          '<Main>distanceSquared'(valuetype Point p1, valuetype Point p2) cil managed
  {
    .maxstack 64
    .locals init (
      [0] float64 dx,
      [1] float64 dy
    )
    ldloca dx
    ldarg p2
    ldfld float64 Point::x
    ldarg p1
    ldfld float64 Point::x
    sub
    stind.r8
    ldloca dy
    ldarg p2
    ldfld float64 Point::y
    ldarg p1
    ldfld float64 Point::y
    sub
    stind.r8
    ldloc dx
    ldc.r8 2.0
    call float64 [mscorlib]System.Math::Pow(float64, float64)
    ldloc dy
    ldc.r8 2.0
    call float64 [mscorlib]System.Math::Pow(float64, float64)
    add
    ret
  } // end of method Program::'<Main>distanceSquared'

  .method assembly hidebysig static int32
          '<Main>factorial'(int32 n) cil managed
  {
    .maxstack 64
    ldarg n
    ldc.i4 1
    cgt
    ldc.i4.0
    ceq
    brfalse m1
    ldc.i4 1
    ret
    br m2
  m1:
    ldarg n
    ldarg n
    ldc.i4 1
    sub
    call int32 Program::'<Main>factorial'(int32)
    mul
    ret
  m2:
    ldc.i4.0
    ret
  } // end of method Program::'<Main>factorial'

} // end of class Program
