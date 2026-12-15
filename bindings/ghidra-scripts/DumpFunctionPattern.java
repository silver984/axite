// @category Whiskey

import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.AddressSetView;
import ghidra.program.model.listing.*;

public class DumpFunctionPattern extends GhidraScript {
  static final int BYTES_PER_LINE = 16;

  @Override
  public void run() throws Exception {
    Function fn = getFunctionContaining(currentAddress);
  
    if (fn == null) {
      println("No function at cursor");
      return;
    }

    AddressSetView body = fn.getBody();
    InstructionIterator instructions = currentProgram.getListing().getInstructions(body, true);
    StringBuilder sb = new StringBuilder();
    int byteCount = 0;

    while (instructions.hasNext()) {
      byte[] bytes = instructions.next().getBytes();

      if (bytes.length == 0) {
          continue;
      }

      int op = bytes[0] & 0xff;
      Integer wildOffset = null;

      // CALL/JMP rel32 and JMP rel8
      if (op == 0xe8 ||
          op == 0xe9 ||
          op == 0xeb) {
          wildOffset = 1;
      }
      // JCC rel8
      else if (op >= 0x70 && op <= 0x7f) {
          wildOffset = 1;
      }
      // JCC rel32
      else if (bytes.length >= 6 &&
               op == 0x0f &&
               (bytes[1] & 0xf0) == 0x80) {
          wildOffset = 2;
      }
      // RIP-relative LEA
      else if (bytes.length >= 7 &&
               (op == 0x48 || op == 0x4c) &&
               (bytes[1] & 0xff) == 0x8d &&
               (bytes[2] & 0xc7) == 0x05) {
        wildOffset = 3;
      }

      for (int i = 0; i < bytes.length; i++) {
        if (byteCount > 0) {
          sb.append(byteCount % BYTES_PER_LINE == 0 ? '\n' : ' ');
        }

        if (wildOffset != null && i >= wildOffset) {
          sb.append("??");
        } else {
          sb.append(String.format("%02X", bytes[i] & 0xff));
        }

        byteCount++;
      }
    }

    println("Function: " + fn.getName() + " @ " + fn.getEntryPoint());
    println(sb.toString());
  }
}
