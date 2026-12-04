import java.util.*;
import java.util.stream.Collectors;

public class Main {
    public static void main(String[] args) {
        System.out.println("=== ЛР 7: Java Collections & Stream API ===\n");

        // 1. Контейнеры: List и Map
        List<BaseEntity> entities = new ArrayList<>();
        entities.add(new Player("Hero", 100, 2, "Sword", 20));
        entities.add(new Boss("Dragon", 200, 45));
        entities.add(new Boss("Goblin", 50, 10));

        Map<String, Integer> monsterKills = new HashMap<>();
        monsterKills.put("Dragon", 1);
        monsterKills.put("Goblin", 5);

        // 2. Алгоритмы: сортировка и поиск
        System.out.println("=== Сортировка по имени ===");
        entities.sort(Comparator.comparing(BaseEntity::getName));
        entities.forEach(e -> System.out.println(e.describe()));

        System.out.println("\n=== Поиск (Stream API) ===");
        entities.stream()
                .filter(e -> e.getName().equals("Dragon"))
                .findFirst()
                .ifPresent(e -> System.out.println("Найден: " + e.describe()));

        // 3. Views: фильтрация живых
        System.out.println("\n=== Фильтрация живых (Stream) ===");
        List<BaseEntity> alive = entities.stream()
                .filter(BaseEntity::isAlive)
                .toList(); // Ленивое вычисление завершается здесь
        alive.forEach(e -> System.out.println(e.getName() + " (ОЗ: " + e.getHealth() + ")"));

        // 4. Замена std::variant (sealed interface + switch)
        System.out.println("\n=== Типы урона (sealed interface) ===");
        List<DamageType> attacks = List.of(
                new PhysicalDamage(20),
                new MagicDamage(30, "Fire"),
                new PoisonDamage(5, 3)
        );

        for (DamageType attack : attacks) {
            // В Java 21 (и 17 с preview) можно использовать switch по типам
            String text = switch (attack) {
                case PhysicalDamage p -> "Физ. урон: " + p.amount();
                case MagicDamage m -> "Маг. урон (" + m.element() + "): " + m.amount();
                case PoisonDamage p -> "Яд: " + p.amount() + " в течение " + p.duration() + " ходов";
            };
            System.out.println(text);
        }

        // 5. Захват переменных (в Java только effectively final)
        System.out.println("\n=== Захват переменных (Java) ===");
        int limit = 50;
        long count = entities.stream()
                .filter(e -> e.getHealth() > limit)
                .count();
        System.out.println("Сущностей с ОЗ > " + limit + ": " + count);
        // limit = 100; // Ошибка компиляции! Java запрещает менять переменную после захвата.

        // 6. Вместо std::function — функциональный интерфейс
        System.out.println("\n=== Функциональный интерфейс в поле ===");
        DamageCalculator calc = new DamageCalculator(base -> base);
        System.out.println("Обычный урон (20): " + calc.calculate(20));
        
        calc.setModifier(base -> base * 2);
        System.out.println("Критический урон (20): " + calc.calculate(20));

        // 7. Обобщенный метод (замена обобщенной лямбды)
        System.out.println("\n=== Обобщенный метод ===");
        List<String> names = List.of("Hero", "Dragon");
        List<Rubles> money = List.of(Rubles.of(10), Rubles.of(50));
        
        printContainer(names);
        printContainer(money);
    }

    // В Java нет обобщенных лямбд, поэтому пишем обобщенный метод
    public static <T> void printContainer(List<T> container) {
        for (T item : container) {
            System.out.print(item + "; ");
        }
        System.out.println();
    }
}