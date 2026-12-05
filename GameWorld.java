public class GameWorld {
    private Player player;
    private Boss boss;

    public GameWorld(Player player, Boss boss) {
        this.player = player;
        this.boss = boss;
    }
    public void startCombat() {
        if (player == null || boss == null) return;
        if (!player.isAlive()) throw new GameRuleException("Игрок мертв");
        
        System.out.println("[Boss] " + boss.getName() + " атакует " + player.getName() + "!");
        player.receiveDamage(boss.getDamage());
        
        if (!boss.isAlive()) throw new GameRuleException("Босс мертв");
        boss.receiveDamage(player.attack());
    }
}