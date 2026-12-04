import java.util.ArrayList;
import java.util.List;

public class Catalog<T extends BaseEntity> {
    private final String name;
    private final List<T> items = new ArrayList<>();

    public Catalog(String name) { this.name = name; }
    public void add(T item) { items.add(item); }
    public T get(int index) { return items.get(index); }
    public int size() { return items.size(); }

    public <U extends T> void takeAll(Catalog<U> other) {
        items.addAll(other.releaseAll());
    }
    public List<T> releaseAll() {
        List<T> released = new ArrayList<>(items);
        items.clear();
        return released;
    }
}