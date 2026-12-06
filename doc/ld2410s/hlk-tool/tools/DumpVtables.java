// Ghidra headless script: prints the first 64 entries of every vftable whose class name matches arg 0 (regex).
// @category LD2410S

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.Symbol;

public class DumpVtables extends GhidraScript {
  @Override
  protected void run() throws Exception {
    String re = getScriptArgs()[0];
    for (Symbol s : currentProgram.getSymbolTable().getSymbols("vftable")) {
      String cls = s.getParentNamespace().getName(true);
      if (!cls.matches(re)) {
        continue;
      }
      println("VTABLE " + cls + " @ " + s.getAddress());
      Address a = s.getAddress();
      for (int i = 0; i < 64; i++) {
        long p = getLong(a.add(8L * i));
        Address t = toAddr(p);
        Function f = getFunctionAt(t);
        if (f == null && i > 0 && getSymbolAt(a.add(8L * i)) != null) {
          break;
        }
        println(String.format("  +0x%03x %s %s", 8 * i, t, f == null ? "?" : f.getName(true)));
      }
    }
  }
}
