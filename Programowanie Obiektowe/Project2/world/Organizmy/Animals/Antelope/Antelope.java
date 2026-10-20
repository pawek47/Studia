package Organizmy.Animals.Antelope;
import Organizmy.Animals.Animal.Animal;
import Organizmy.Organizm.Organizm;
import world.World;
import java.awt.Color;
public class Antelope extends Animal {
    public Antelope(World world, int x, int y) {
        this.world = world;
        this.x = x; this.y = y;
        this.strength = 4;
        this.initiative = 4;
        world.addOrganism(this);
    }
    public Antelope(World world) {
        this.world = world;
        this.strength = 4;
        this.initiative = 4;
        world.generateCoordinates(this);
        world.addOrganism(this);
    }

    @Override
    public void action() {
        age++;
        int[] move = randomMove(x, y, 2);
        tryMove(move[0], move[1]);
    }

    @Override
    public void collision(Organizm attacker) {
        if (this.getClass() == attacker.getClass()) {
            if (this.age >= 25 && attacker.getAge() >= 25) {
                int[] pos = freeNeighbor(x, y);
                if (pos != null) {
                    createOffspring(pos[0], pos[1]);
                    world.addLog("Antylopa rozmnożyła się!");
                }
            }
            return;
        }

        if (random.nextBoolean()) {
            int attempts = 0, nx, ny;
            do {
                int[] move = randomMove(x, y, 2);
                nx = move[0]; ny = move[1];
                attempts++;
            } while (attempts < 20 && (!inBounds(nx, ny) || world.isOccupied(ny, nx)));

            if (inBounds(nx, ny) && !world.isOccupied(ny, nx)) {
                world.setAt(attacker.getY(), attacker.getX(), null);
                world.setAt(this.y, this.x, attacker);
                attacker.setX(this.x); attacker.setY(this.y);
                world.setAt(ny, nx, this);
                this.x = nx; this.y = ny;
                world.addLog("Antylopa uciekła od " + attacker.getNameWhenDead() + "!");
                return;
            }
        }

        fight(attacker);
    }

    @Override public char getSymbol() { return 'A'; }
    @Override public Color getColor() { return new Color(180, 140, 70); }
    @Override public String getNameWhenDead() { return "Antylopę"; }
    @Override public String getNameWhenWon()  { return "Antylopa"; }
    @Override public Organizm createOffspring(int x, int y) { return new Antelope(world, x, y); }
}
