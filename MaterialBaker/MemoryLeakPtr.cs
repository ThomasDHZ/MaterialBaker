using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading.Tasks;

namespace MaterialBaker
{
    [StructLayout(LayoutKind.Sequential)]
    public unsafe struct MemoryLeakPtr
    {
        public void* PtrAddress;
        public size_t PtrElements;
        public bool isArray;
        public IntPtr DanglingPtrMessage;
        public IntPtr File;
        public IntPtr Line;
        public IntPtr Function;
        public IntPtr Notes;
    }
}
