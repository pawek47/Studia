package world;
import Organizmy.Organizm.Organizm;
import Organizmy.Animals.Human.Human;
import Organizmy.Animals.Wolf.Wolf;
import Organizmy.Animals.Sheep.Sheep;
import Organizmy.Animals.Fox.Fox;
import Organizmy.Animals.Turtle.Turtle;
import Organizmy.Animals.Antelope.Antelope;
import Organizmy.Plants.Grass.Grass;
import Organizmy.Plants.Milkweed.Milkweed;
import Organizmy.Plants.Guarana.Guarana;
import Organizmy.Plants.NightshadeBerries.NightshadeBerries;
import Organizmy.Plants.SosnowskiHogweed.SosnowskiHogweed;
import java.io.*;
import java.util.*;

public class World implements Serializable {
    private static final long serialVersionUID = 1L;

    private int width, height;
    private int turn = 0;
    private Organizm[][] grid;
    private List<Organizm> organisms;
    private List<String> logs;
    private Human human;

    public World(int width, int height) {
        this.width = width;
        this.height = height;
        grid = new Organizm[height][width];
        organisms = new ArrayList<>();
        logs = new ArrayList<>();
    }


    public void addOrganism(Organizm org) {
        org.setWorld(this);
        organisms.add(org);
        if (org.getY() >= 0 && org.getX() >= 0) {
            grid[org.getY()][org.getX()] = org;
        }
        if (org instanceof Human) human = (Human) org;
    }

    public void generateCoordinates(Organizm org) {
        Random rand = new Random();
        int gx, gy, attempts = 0;
        do {
            gx = rand.nextInt(width);
            gy = rand.nextInt(height);
            attempts++;
        } while (grid[gy][gx] != null && attempts < 10_000);
        org.setX(gx); org.setY(gy);
    }

    public boolean isOccupied(int row, int col) {
        return grid[row][col] != null;
    }

    public Organizm getAt(int row, int col) {
        return grid[row][col];
    }

    public void setAt(int row, int col, Organizm org) {
        if (row >= 0 && col >= 0 && row < height && col < width) {
            grid[row][col] = org;
        }
    }

    public void moveOrganism(Organizm org, int newX, int newY) {
        if (grid[org.getY()][org.getX()] == org) grid[org.getY()][org.getX()] = null;
        org.setX(newX); org.setY(newY);
        grid[newY][newX] = org;
    }


    public void doTurn() {
        logs.clear();
        List<Organizm> toProcess = new ArrayList<>(organisms);
        toProcess.sort((a, b) -> {
            if (a.getInitiative() != b.getInitiative()) return b.getInitiative() - a.getInitiative();
            return b.getAge() - a.getAge();
        });
        for (Organizm org : toProcess) {
            if (!org.isDead) org.action();
        }
        organisms.removeIf(org -> {
            if (org.isDead) {
                if (org instanceof Human) human = null;
                return true;
            }
            return false;
        });
        turn++;
    }


    public void addLog(String msg) { logs.add(msg); }
    public List<String> getLogs() { return Collections.unmodifiableList(logs); }


    public int getWidth()  { return width; }
    public int getHeight() { return height; }
    public int getTurn()   { return turn; }
    public List<Organizm> getOrganisms() { return organisms; }
    public Human getHuman() { return human; }
    public Organizm[][] getGrid() { return grid; }


    public void save(String filename) throws IOException {
        try (PrintWriter pw = new PrintWriter(new FileWriter(filename))) {
            pw.println(width + " " + height + " " + turn);
            for (Organizm org : organisms) {
                pw.println(org.getSaveString());
            }
        }
    }

    public static World load(String filename) throws IOException {
        try (BufferedReader br = new BufferedReader(new FileReader(filename))) {
            String[] dims = br.readLine().trim().split("\\s+");
            int w = Integer.parseInt(dims[0]);
            int h = Integer.parseInt(dims[1]);
            int savedTurn = Integer.parseInt(dims[2]);
            World world = new World(w, h);
            world.turn = savedTurn;

            String line;
            while ((line = br.readLine()) != null) {
                line = line.trim();
                if (line.isEmpty()) continue;
                String[] parts = line.split("\\s+");
                String type    = parts[0];
                int ox         = Integer.parseInt(parts[1]);
                int oy         = Integer.parseInt(parts[2]);
                int oAge       = Integer.parseInt(parts[3]);
                int oStrength  = Integer.parseInt(parts[4]);

                Organizm org = createByType(type, world, ox, oy);
                if (org == null) continue;
                org.setAge(oAge);
                org.setStrength(oStrength);

                if (org instanceof Human && parts.length >= 10) {
                    Human humanOrg = (Human) org;
                    boolean sa = parts[5].equals("1");
                    if (sa) { humanOrg.activateShield(); }
                }
            }
            return world;
        }
    }

    private static Organizm createByType(String type, World w, int x, int y) {
        switch (type) {
            case "Wolf":              return new Wolf(w, x, y);
            case "Sheep":             return new Sheep(w, x, y);
            case "Fox":               return new Fox(w, x, y);
            case "Turtle":            return new Turtle(w, x, y);
            case "Antelope":          return new Antelope(w, x, y);
            case "Human":             return new Human(w, x, y);
            case "Grass":             return new Grass(w, x, y);
            case "Milkweed":          return new Milkweed(w, x, y);
            case "Guarana":           return new Guarana(w, x, y);
            case "NightshadeBerries": return new NightshadeBerries(w, x, y);
            case "SosnowskiHogweed":  return new SosnowskiHogweed(w, x, y);
            default:                  return null;
        }
    }
}
