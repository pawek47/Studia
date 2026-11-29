package Organizmy.Plants.NightshadeBerries;
import Organizmy.Plants.Plant.Plant;
import Organizmy.Organizm.Organizm;
import world.World;
import java.awt.Color;

public class NightshadeBerries extends Plant {
    public NightshadeBerries(World world, int x, int y) {
        this.world = world; this.x = x; this.y = y;
        this.strength = 99;
        world.addOrganism(this);
    }
    public NightshadeBerries(World world) {
        this.world = world;
        this.strength = 99;
        world.generateCoordinates(this);
        world.addOrganism(this);
    }

    @Override
    public void collision(Organizm attacker) {
        attacker.isDead = true;
        world.setAt(attacker.getY(), attacker.getX(), null);
        world.addLog(attacker.getNameWhenWon() + " zjadło Wilcze Jagody i zginęło!");
    }

    @Override public char getSymbol() { return 'B'; }
    @Override public Color getColor() { return new Color(90, 10, 130); }
    @Override public String getNameWhenDead() { return "Wilcze Jagody"; }
    @Override public String getNameWhenWon()  { return "Wilcze Jagody"; }
    @Override public Organizm createOffspring(int x, int y) { return new NightshadeBerries(world, x, y); }
}
