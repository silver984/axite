// @category Whiskey

import java.util.List;

import ghidra.app.script.GhidraScript;
import ghidra.app.util.NamespaceUtils;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;

public class ClassUnwrap extends GhidraScript {
  @Override
  public void run() throws Exception {
    String name = askString("Class Name", "Enter full class name:");;
    List<Namespace> matches = NamespaceUtils.getNamespaceByPath(currentProgram, 
                                                                currentProgram.getGlobalNamespace(), 
                                                                name);
    if (matches.isEmpty()) {
      println("No namespace for " + name);
      return;
    }
    for (Namespace ns : matches) {
      if (ns instanceof GhidraClass) {
        inspect((GhidraClass) ns);
        break;
      }
    }
  }

  public void inspect(GhidraClass ns) {
    SymbolIterator symbols = currentProgram.getSymbolTable().getSymbols(ns);
    FunctionManager fnManager = currentProgram.getFunctionManager();
    
    while (symbols.hasNext()) {
      Symbol symbol = symbols.next();
      
      if (symbol.getSymbolType() == SymbolType.FUNCTION) {
        Function fn = fnManager.getFunctionAt(symbol.getAddress());
        if (fn != null) {
          println(fn.getPrototypeString(true, false));
        }
      }
    }
  }

  static boolean isVirtual(String mangled) {
    int at = mangled.indexOf("@@");
    if (at < 0 || at + 3 >= mangled.length()) {
      return false;
    }
    char c = mangled.charAt(at + 2);
    return c == 'U' || c == 'M';
  }
}
