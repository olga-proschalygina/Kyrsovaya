public sealed interface DamageType permits PhysicalDamage, MagicDamage, PoisonDamage {}

record PhysicalDamage(int amount) implements DamageType {}
record MagicDamage(int amount, String element) implements DamageType {}
record PoisonDamage(int amount, int duration) implements DamageType {}