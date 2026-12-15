package axite;

public class Type {
  public final String name;
  public final String namespace;
  public final TypeQualifiers qualifier;
  public final TypeSpecifier specifier;

  public Type(String name, String namespace, TypeQualifiers qualifier, TypeSpecifier specifier) {
    this.name = name;
    this.namespace = namespace;
    this.qualifier = qualifier;
    this.specifier = specifier;
  }
}
