public final class Player extends BaseEntity {
    private final Weapon weapon;
    private int potions;
    private ICombatStrategy strategy;

    public Player(String name, int health, int potions, String wName, int wDamage) {
        super(name, health);
        if (potions < 0) throw new GameRuleException("Зелий < 0");
        this.potions = potions;
        this.weapon = new Weapon(wName, wDamage);
        this.strategy = new NormalDamageStrategy();
    }
    public Player(Player other) {
        super(other);
        this.potions = other.potions;
        this.weapon = new Weapon(other.weapon.getName(), other.weapon.attack());
        this.strategy = new NormalDamageStrategy();
    }
    @Override
    public BaseEntity cloneEntity() { return new Player(this); }
    @Override
    public String describe() { return super.describe() + ", зелий: " + potions; }
    @Override
    public String getTypeName() { return "Игрок"; }
    @Override
    public String getAttackMessage() { return "Игрок атакует!"; }
    
    public int attack() {
        int dmg = strategy.calculateDamage(weapon.attack());
        return dmg;
    }
    public void setStrategy(ICombatStrategy strategy) { this.strategy = strategy; }
}