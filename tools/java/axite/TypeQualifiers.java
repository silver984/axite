package axite;

import java.util.ArrayList;
import java.util.List;

public class TypeQualifiers {
  public final Boolean isConst;
  public final Boolean isVolatile;
  public final TypeModifier modifier;
  public final List<TypeQualifiers> qualifiers;

  public TypeQualifiers(Boolean isConst, Boolean isVolatile, TypeModifier modifier) {
    this.isConst = isConst;
    this.isVolatile = isVolatile;
    this.modifier = modifier;
    qualifiers = new ArrayList<>(0);
  }

  public TypeQualifiers(Boolean isConst, Boolean isVolatile, TypeModifier modifier,
                        List<TypeQualifiers> qualifiers) {
    this.isConst = isConst;
    this.isVolatile = isVolatile;
    this.modifier = modifier;
    this.qualifiers = qualifiers;
  }
}
