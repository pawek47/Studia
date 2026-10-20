package Organizmy.Plants.Milkweed;
import Organizmy.Plants.Plant.Plant;
import Organizmy.Organizm.Organizm;
import world.World;
import java.awt.Color;

public class Milkweed extends Plant {
    public Milkweed(World world, int x, int y) {
        this.world = world; this.x = x; this.y = y;
        world.addOrganism(this);
    }
    public Milkweed(World world) {
        this.world = world;
        world.generateCoordinates(this);
        world.addOrganism(this);
    }

    @Override
    public void action() {
        age++;
        for(int i=0;i<3;i++)trySpread();
    }

    @Override public char getSymbol() { return 'M'; }
    @Override public Color getColor() { return new Color(140, 210, 140); }
    @Override public String getNameWhenDead() { return "Mlecz"; }
    @Override public String getNameWhenWon()  { return "Mlecz"; }
    @Override public Organizm createOffspring(int x, int y) { return new Milkweed(world, x, y); }
}
