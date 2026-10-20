package Organizmy.Plants.SosnowskiHogweed;
import Organizmy.Plants.Plant.Plant;
import Organizmy.Organizm.Organizm;
import world.World;
import java.awt.Color;
import java.util.*;

public class SosnowskiHogweed extends Plant {
    public SosnowskiHogweed(World world, int x, int y) {
        this.world = world; this.x = x; this.y = y;
        this.strength = 10;
        world.addOrganism(this);
    }
    public SosnowskiHogweed(World world) {
        this.world = world;
        this.strength = 10;
        world.generateCoordinates(this);
        world.addOrganism(this);
    }

    @Override
    public void action() {
        age++;
        killAdjacentAnimals();
    }

    private void killAdjacentAnimals() {
        int[][] dirs = {{0,-1},{0,1},{-1,0},{1,0}};
        List<Organizm> toKill = new ArrayList<>();
        for (int[] d : dirs) {
            int nx = x + d[0], ny = y + d[1];
            if (nx >= 0 && ny >= 0 && nx < world.getWidth() && ny < world.getHeight()) {
                Organizm org = world.getAt(ny, nx);
                if (org != null && org.isAnimal()) {
                    toKill.add(org);
                }
            }
        }
        for (Organizm org : toKill) {
            org.isDead = true;
            world.setAt(org.getY(), org.getX(), null);
            world.addLog("Barszcz Sosnowskiego zabił " + org.getNameWhenDead() + "!");
        }
    }

    @Override
    public void collision(Organizm attacker) {
        attacker.isDead = true;
        world.setAt(attacker.getY(), attacker.getX(), null);
        world.addLog(attacker.getNameWhenWon() + " zjadło Barszcz Sosnowskiego i zginęło!");
    }

    @Override public char getSymbol() { return 'H'; }
    @Override public Color getColor() { return new Color(139, 69, 19); }
    @Override public String getNameWhenDead() { return "Barszczu Sosnowskiego"; }
    @Override public String getNameWhenWon()  { return "Barszcz Sosnowskiego"; }
    @Override public Organizm createOffspring(int x, int y) { return new SosnowskiHogweed(world, x, y); }
}
