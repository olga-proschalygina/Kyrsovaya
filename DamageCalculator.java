import java.util.function.IntUnaryOperator;

public class DamageCalculator {
    private IntUnaryOperator modifier;

    public DamageCalculator(IntUnaryOperator modifier) {
        this.modifier = modifier;
    }
    public void setModifier(IntUnaryOperator modifier) {
        this.modifier = modifier;
    }
    public int calculate(int baseDamage) {
        return modifier.applyAsInt(baseDamage);
    }
}