package Organizmy.Animals.Fox;
import Organizmy.Animals.Animal.Animal;
import Organizmy.Organizm.Organizm;
import world.World;
import java.awt.Color;
public class Fox extends Animal {
    public Fox(World world, int x, int y) {
        this.world = world;
        this.x = x; this.y = y;
        this.strength = 3;
        this.initiative = 7;
        world.addOrganism(this);
    }
    public Fox(World world) {
        this.world = world;
        this.strength = 3;
        this.initiative = 7;
        world.generateCoordinates(this);
        world.addOrganism(this);
    }

    @Override
    public void action() {
        age++;
        int[] move = randomMove(x, y, 1);
        int nx = move[0], ny = move[1];
        if (!inBounds(nx, ny)) return;
        if (world.isOccupied(ny, nx)) {
            Organizm target = world.getAt(ny, nx);
            if (target.getStrength() > this.strength) return; 
            if (!target.didReturnAttack(this)) target.collision(this);
        } else {
            world.moveOrganism(this, nx, ny);
        }
    }

    @Override public char getSymbol() { return 'F'; }
    @Override public Color getColor() { return new Color(220, 120, 20); }
    @Override public String getNameWhenDead() { return "Lisa"; }
    @Override public String getNameWhenWon()  { return "Lis"; }
    @Override public Organizm createOffspring(int x, int y) { return new Fox(world, x, y); }
}
