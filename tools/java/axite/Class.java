package axite;

import java.util.List;

public class Class {
  public final String name;
  public final String namespace;
  public final List<Function> functions;
  public final List<Variable> fields;

  public Class(String name, String namespace, List<Function> functions, List<Variable> fields) {
    this.name = name;
    this.namespace = namespace;
    this.functions = functions;
    this.fields = fields;
  }
}
