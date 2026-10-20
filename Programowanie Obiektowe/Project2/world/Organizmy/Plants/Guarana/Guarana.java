package Organizmy.Plants.Guarana;
import Organizmy.Plants.Plant.Plant;
import Organizmy.Organizm.Organizm;
import world.World;
import java.awt.Color;

public class Guarana extends Plant {
    public Guarana(World world, int x, int y) {
        this.world = world; this.x = x; this.y = y;
        world.addOrganism(this);
    }
    public Guarana(World world) {
        this.world = world;
        world.generateCoordinates(this);
        world.addOrganism(this);
    }

    @Override
    public void collision(Organizm attacker) {
        attacker.setStrength(attacker.getStrength() + 3);
        world.setAt(attacker.getY(), attacker.getX(), null);
        attacker.setX(this.x); attacker.setY(this.y);
        world.setAt(this.y, this.x, attacker);
        this.isDead = true;
        world.addLog(attacker.getNameWhenWon() + " zjadło Guaranę – siła +3! (teraz: " + attacker.getStrength() + ")");
    }

    @Override public char getSymbol() { return 'U'; }
    @Override public Color getColor() { return new Color(255, 220, 0); }
    @Override public String getNameWhenDead() { return "Guaranę"; }
    @Override public String getNameWhenWon()  { return "Guarana"; }
    @Override public Organizm createOffspring(int x, int y) { return new Guarana(world, x, y); }
}
