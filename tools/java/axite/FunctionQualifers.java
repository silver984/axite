package axite;

public class FunctionQualifers {
  public final Boolean isConst;
  public final Boolean isVolatile;
  public final FunctionRefQualifier refQualifier;
  
  public FunctionQualifers(Boolean isConst, Boolean isVolatile, FunctionRefQualifier refQualifier) {
    this.isConst = isConst;
    this.isVolatile = isVolatile;
    this.refQualifier = refQualifier;
  }
}
