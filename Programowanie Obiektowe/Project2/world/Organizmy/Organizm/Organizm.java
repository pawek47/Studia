package Organizmy.Organizm;
import world.World;
import java.awt.Color;
import java.io.Serializable;

public abstract class Organizm implements Serializable {
    private static final long serialVersionUID = 1L;

    protected int strength;
    protected int initiative;
    protected int x, y;
    protected int age = 0;
    public boolean isDead = false;
    protected transient World world;

    public abstract void action();
    public abstract void collision(Organizm attacker);
    public abstract char getSymbol();
    public abstract Color getColor();
    public abstract String getNameWhenDead();
    public abstract String getNameWhenWon();
    public abstract Organizm createOffspring(int x, int y);

    public boolean didReturnAttack(Organizm attacker) { return false; }
    public boolean isAnimal() { return false; }

    public int getStrength() { return strength; }
    public void setStrength(int s) { this.strength = s; }
    public int getInitiative() { return initiative; }
    public int getX() { return x; }
    public int getY() { return y; }
    public int getAge() { return age; }
    public void setAge(int a) { this.age = a; }
    public void setX(int nx) { this.x = nx; }
    public void setY(int ny) { this.y = ny; }
    public void setWorld(World w) { this.world = w; }
    public World getWorld() { return world; }

    public String getSaveString() {
        return getClass().getSimpleName() + " " + x + " " + y + " " + age + " " + strength;
    }
}
