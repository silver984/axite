package axite;

public class Variable {
  public final String name;
  public final Type type;
  public final Integer length;

  public Variable(String name, Type type, Integer length) {
    this.name = name;
    this.type = type;
    this.length = length;
  }
}


