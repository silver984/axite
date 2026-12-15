package axite;

import java.util.List;

public class Function {
  public final String name;
  public final Type returnType;
  public final List<Variable> args;
  public final FunctionQualifers qualifers;
  public final FunctionSpecifiers specifiers;

  public Function(String name, Type returnType, List<Variable> args, FunctionQualifers qualifers,
                  FunctionSpecifiers specifiers) {
    this.name = name;
    this.returnType = returnType;
    this.args = args;
    this.qualifers = qualifers;
    this.specifiers = specifiers;
  }
}
