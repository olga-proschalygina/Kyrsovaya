public class Main {
    public static void printInfo(Player p) { System.out.println("Перегрузка (Player): " + p.getName()); }
    public static void printInfo(int id) { System.out.println("Перегрузка (int): ID = " + id); }

    public static <T extends Number> double percent(T part, T whole) {
        return 100.0 * part.doubleValue() / whole.doubleValue();
    }

    public static void main(String[] args) {
        try {
            System.out.println("=== 1. Перегрузка функций ===");
            Player hero = new Player("Hero", 100, 1, "Excalibur", 20);
            printInfo(hero);
            printInfo(42);

            System.out.println("\n=== 2. Замена операторов в Java ===");
            Rubles fine = Rubles.of(10);
            Rubles deposit = new Rubles(25050);
            Rubles total = fine.times(12).plus(deposit);
            System.out.println("Сумма: " + total);

            System.out.println("\n=== 3. Вывод через toString ===");
            Boss boss = new Boss("Dragon", 200, 45);
            System.out.println(hero.describe()); 
            System.out.println(boss.describe());

            System.out.println("\n=== 4. Обобщенный метод ===");
            System.out.println("Процент: " + percent(3, 12) + "%");

            System.out.println("\n=== 5. Обобщенный класс ===");
            Catalog<Player> players = new Catalog<>("Герои");
            players.add((Player) hero.cloneEntity());
            System.out.println("Игроков в каталоге: " + players.size());

            System.out.println("\n=== 6. Бой через GameWorld ===");
            GameWorld world = new GameWorld(hero, boss);
            world.startCombat();

        } catch (Exception e) {
            System.err.println("Ошибка: " + e.getMessage());
        }
    }
}