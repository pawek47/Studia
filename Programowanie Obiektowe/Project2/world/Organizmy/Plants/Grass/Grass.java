package Organizmy.Plants.Grass;
import Organizmy.Plants.Plant.Plant;
import Organizmy.Organizm.Organizm;
import world.World;
import java.awt.Color;

public class Grass extends Plant {
    public Grass(World world, int x, int y) {
        this.world = world; this.x = x; this.y = y;
        world.addOrganism(this);
    }
    public Grass(World world) {
        this.world = world;
        world.generateCoordinates(this);
        world.addOrganism(this);
    }
    @Override public char getSymbol() { return 'G'; }
    @Override public Color getColor() { return new Color(80, 190, 80); }
    @Override public String getNameWhenDead() { return "Trawę"; }
    @Override public String getNameWhenWon()  { return "Trawa"; }
    @Override public Organizm createOffspring(int x, int y) { return new Grass(world, x, y); }
}
