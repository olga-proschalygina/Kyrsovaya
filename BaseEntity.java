public abstract class BaseEntity implements IAttackable {
    private static int nextId = 1;
    protected final int id;
    protected String name;
    protected int health;
    protected int maxHealth;

    public BaseEntity(String name, int health) {
        if (health <= 0) throw new GameRuleException("Здоровье <= 0");
        this.id = nextId++;
        this.name = name; this.health = health; this.maxHealth = health;
        System.out.println("[BaseEntity] Создан: " + name + " (ID: " + id + ")");
    }
    public BaseEntity(BaseEntity other) {
        this.id = nextId++;
        this.name = other.name; this.health = other.health; this.maxHealth = other.maxHealth;
    }
    @Override
    public void receiveDamage(int damage) {
        if (damage <= 0) throw new GameRuleException("Урон <= 0");
        this.health = Math.max(0, this.health - damage);
        System.out.println("[BaseEntity] " + name + " урон " + damage + ". ОЗ: " + health);
    }
    public abstract BaseEntity cloneEntity();
    public String describe() { return "[" + id + "] " + name; }
    public String getTypeName() { return "Сущность"; }
    public String getName() { return name; }
    public int getHealth() { return health; }
    public boolean isAlive() { return health > 0; }
}