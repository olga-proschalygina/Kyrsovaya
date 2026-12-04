public class Boss extends BaseEntity {
    private final int damage;

    public Boss(String name, int health, int damage) {
        super(name, health);
        if (damage <= 0) throw new GameRuleException("Урон <= 0");
        this.damage = damage;
    }
    public Boss(Boss other) {
        super(other);
        this.damage = other.damage;
    }
    @Override
    public BaseEntity cloneEntity() { return new Boss(this); }
    @Override
    public String describe() { return "БОСС: " + name + " (Урон: " + damage + ")"; }
    @Override
    public String getTypeName() { return "Босс"; }
    @Override
    public String getAttackMessage() { return "Босс атакует!"; }

    public int getDamage() { return damage; }
}