package Organizmy.Plants.Plant;
import Organizmy.Organizm.Organizm;
import world.World;
import java.util.Random;

public abstract class Plant extends Organizm {
    protected static final Random random = new Random();
    private static final int SPREAD_CHANCE = 3; 

    public Plant() {
        this.initiative = 0;
        this.strength = 0;
    }

    @Override
    public void action() {
        age++;
    }

    protected void trySpread() {
        if (random.nextInt(100) < SPREAD_CHANCE) {
            doSpread();
        }
    }

    protected void doSpread() {
        int[] pos = freeNeighbor();
        if (pos != null) {
            createOffspring(pos[0], pos[1]); 
        }
    }

    protected int[] freeNeighbor() {
        int[][] dirs = {{0,-1},{0,1},{-1,0},{1,0}};
        // Shuffle for randomness
        for (int i = 3; i > 0; i--) {
            int j = random.nextInt(i + 1);
            int[] tmp = dirs[i]; dirs[i] = dirs[j]; dirs[j] = tmp;
        }
        for (int[] d : dirs) {
            int nx = x + d[0], ny = y + d[1];
            if (nx >= 0 && ny >= 0 && nx < world.getWidth() && ny < world.getHeight()) {
                if (!world.isOccupied(ny, nx)) return new int[]{nx, ny};
            }
        }
        return null;
    }

    @Override
    public void collision(Organizm attacker) {
        world.setAt(attacker.getY(), attacker.getX(), null);
        attacker.setX(this.x);
        attacker.setY(this.y);
        world.setAt(this.y, this.x, attacker);
        this.isDead = true;
        world.addLog(attacker.getNameWhenWon() + " zjadło " + getNameWhenDead());
    }
}
