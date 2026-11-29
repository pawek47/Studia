package Organizmy.Animals.Sheep;
import Organizmy.Animals.Animal.Animal;
import Organizmy.Organizm.Organizm;
import world.World;
import java.awt.Color;

public class Sheep extends Animal {
    public Sheep(World world, int x, int y) {
        this.world = world;
        this.x = x; this.y = y;
        this.strength = 4;
        this.initiative = 4;
        world.addOrganism(this);
    }
    public Sheep(World world) {
        this.world = world;
        this.strength = 4;
        this.initiative = 4;
        world.generateCoordinates(this);
        world.addOrganism(this);
    }
    @Override public char getSymbol() { return 'S'; }
    @Override public Color getColor() { return new Color(230, 230, 230); }
    @Override public String getNameWhenDead() { return "Owcę"; }
    @Override public String getNameWhenWon()  { return "Owca"; }
    @Override public Organizm createOffspring(int x, int y) { return new Sheep(world, x, y); }
}
