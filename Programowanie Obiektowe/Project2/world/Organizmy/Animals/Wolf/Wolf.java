package Organizmy.Animals.Wolf;
import Organizmy.Animals.Animal.Animal;
import Organizmy.Organizm.Organizm;
import world.World;
import java.awt.Color;

public class Wolf extends Animal {
    public Wolf(World world, int x, int y) {
        this.world = world;
        this.x = x; this.y = y;
        this.strength = 9;
        this.initiative = 5;
        world.addOrganism(this);
    }
    public Wolf(World world) {
        this.world = world;
        this.strength = 9;
        this.initiative = 5;
        world.generateCoordinates(this);
        world.addOrganism(this);
    }
    @Override public char getSymbol() { return 'W'; }
    @Override public Color getColor() { return new Color(100, 100, 110); }
    @Override public String getNameWhenDead() { return "Wilka"; }
    @Override public String getNameWhenWon()  { return "Wilk"; }
    @Override public Organizm createOffspring(int x, int y) { return new Wolf(world, x, y); }
}
