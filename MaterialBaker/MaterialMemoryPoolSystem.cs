using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading.Tasks;

namespace MaterialBaker
{
    public class MaterialMemoryPoolSystem
    {
        public static void StartUp()
        {
            DLLSystem.CallDLLFunc(() => MaterialMemoryPoolSystem_StartUp());
        }
        [DllImport(DLLSystem.MaterialBakerDLL, CallingConvention = CallingConvention.StdCall)] private static extern void MaterialMemoryPoolSystem_StartUp();
    }
}
