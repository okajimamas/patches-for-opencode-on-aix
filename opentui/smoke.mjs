// node --experimental-ffi smoke.mjs /abs/path/libopentui.so
import { dlopen } from "node:ffi"
const { functions: f } = dlopen(process.argv[2], {
  ot_context_abi_version: { arguments: [], return: "u32" },
  getArenaAllocatedBytes: { arguments: [], return: "u64" },
  yogaNodeCreate: { arguments: [], return: "pointer" },
  yogaNodeStyleSetFloat: { arguments: ["pointer", "u32", "f32"], return: "void" },
  yogaNodeCalculateLayout: { arguments: ["pointer", "f32", "f32", "u32"], return: "void" },
  yogaNodeLayoutGetEdge: { arguments: ["pointer", "u32", "u32"], return: "f32" },
  yogaNodeFree: { arguments: ["pointer"], return: "void" },
})
console.log("abi", f.ot_context_abi_version(), "arena", f.getArenaAllocatedBytes())
const node = f.yogaNodeCreate()
f.yogaNodeCalculateLayout(node, 80, 24, 1)
console.log("layout edge", f.yogaNodeLayoutGetEdge(node, 0, 0))
f.yogaNodeFree(node)
console.log("smoke ok")
