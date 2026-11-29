package Organizmy.Animals.Turtle;
import Organizmy.Animals.Animal.Animal;
import Organizmy.Organizm.Organizm;
import world.World;
import java.awt.Color;
public class Turtle extends Animal {
    public Turtle(World world, int x, int y) {
        this.world = world;
        this.x = x; this.y = y;
        this.strength = 2;
        this.initiative = 1;
        world.addOrganism(this);
    }
    public Turtle(World world) {
        this.world = world;
        this.strength = 2;
        this.initiative = 1;
        world.generateCoordinates(this);
        world.addOrganism(this);
    }

    @Override
    public void action() {
        age++;
        if (random.nextInt(4) == 0) { 
            int[] move = randomMove(x, y, 1);
            tryMove(move[0], move[1]);
        }
    }

    @Override
    public boolean didReturnAttack(Organizm attacker) {
        if (attacker.getStrength() < 5) {
            world.addLog("Żółw odparł atak " + attacker.getNameWhenDead() + "!");
            return true; 
        }
        return false;
    }

    @Override public char getSymbol() { return 'T'; }
    @Override public Color getColor() { return new Color(30, 140, 30); }
    @Override public String getNameWhenDead() { return "Żółwia"; }
    @Override public String getNameWhenWon()  { return "Żółw"; }
    @Override public Organizm createOffspring(int x, int y) { return new Turtle(world, x, y); }
}
