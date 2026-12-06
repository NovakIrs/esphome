// Ghidra headless post-script: decompiles every non-thunk function of the current program.
// Args: <output dir>. Writes <program>.c (all functions, address order) and <program>.functions.tsv
// (address, size, name, calling convention).
// @category LD2410S

import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileOptions;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.FunctionIterator;

import java.io.File;
import java.io.PrintWriter;

public class DecompileAll extends GhidraScript {
  @Override
  protected void run() throws Exception {
    String[] args = getScriptArgs();
    File dir = new File(args[0]);
    dir.mkdirs();
    String name = currentProgram.getName();
    DecompInterface ifc = new DecompInterface();
    ifc.setOptions(new DecompileOptions());
    ifc.openProgram(currentProgram);
    try (PrintWriter c = new PrintWriter(new File(dir, name + ".c"), "UTF-8");
         PrintWriter t = new PrintWriter(new File(dir, name + ".functions.tsv"), "UTF-8")) {
      c.println("// Ghidra 12.2 pseudo-C of " + name + " (for reading only, not compilable)");
      FunctionIterator it = currentProgram.getFunctionManager().getFunctions(true);
      while (it.hasNext() && !monitor.isCancelled()) {
        Function f = it.next();
        if (f.isThunk() || f.isExternal()) {
          continue;
        }
        t.println(f.getEntryPoint() + "\t" + f.getBody().getNumAddresses() + "\t" + f.getName(true) + "\t"
            + f.getCallingConventionName());
        DecompileResults r = ifc.decompileFunction(f, 60, monitor);
        c.println();
        c.println("// " + f.getEntryPoint() + " " + f.getName(true));
        if (r != null && r.decompileCompleted()) {
          c.print(r.getDecompiledFunction().getC());
        } else {
          c.println("// decompilation failed: " + (r == null ? "null" : r.getErrorMessage()));
        }
      }
    }
    ifc.dispose();
  }
}
