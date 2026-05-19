import java.util.ArrayList;
import java.util.List;

public class World {
    private int width;
    private int height;
    private int turn = 0;
    public boolean endGame = false;

    private Organizm[][] plansza;
    private List<Organizm> organizms;
    private List<String> logs;

    // Założenie: Masz klasę Human
    private Human human;
    private static final int ADJUSTMENT = 1;

    public World(int width, int height) {
        this.width = width;
        this.height = height;
        int totalWidth = width + ADJUSTMENT + 1;
        int totalHeight = height + ADJUSTMENT + 1;

        plansza = new Organizm[totalHeight][totalWidth];
        organizms = new ArrayList<>();
        logs = new ArrayList<>();
    }

    public void actionOrder() {
        // Sortowanie organizmów po inicjatywie, potem po wieku
        organizms.sort((a, b) -> {
            if (a.getInitiative() == b.getInitiative()) {
                return Integer.compare(b.getAge(), a.getAge());
            }
            return Integer.compare(b.getInitiative(), a.getInitiative());
        });

        for (int i = 0; i < organizms.size(); i++) {
            if (!organizms.get(i).isDead) {
                organizms.get(i).action();
            }
        }

        // Usunięcie martwych organizmów z listy w Javie (zastępuje delete)
        organizms.removeIf(org -> org.isDead);
    }

    public void drawWorld() {
        // W Javie czyszczenie konsoli zależy od systemu, tu prosta pusta linia / trik z kodami ANSI
        System.out.print("\033[H\033[2J");
        System.out.flush();

        System.out.println("\033[1mPawel Lipiak, s208448   Turn: " + turn);

        for (int y = 0; y <= height + ADJUSTMENT; y++) {
            for (int x = 0; x <= width + ADJUSTMENT; x++) {
                if ((y == height + ADJUSTMENT || y == 0) && x != width + ADJUSTMENT) {
                    System.out.print("-");
                } else if (y == 0 && x == width + ADJUSTMENT) {
                    System.out.print("-  \033[1mLOGI:\033[0m");
                } else if (x == width + ADJUSTMENT || x == 0) {
                    System.out.print("|");
                } else if (plansza[y][x] != null) {
                    plansza[y][x].draw();
                } else {
                    System.out.print(" ");
                }
            }
            if (y >= 1 && (y - 1) < logs.size()) {
                System.out.print("  " + logs.get(y - 1));
            }
            System.out.println();
        }

        System.out.println("\033[1mLEGENDA: \033[0m");
        System.out.println("@ - Czlowiek, A - Antylopa, S - Owca, U - Guarana, T - Zolw");
        System.out.println("H - Barszcz Sosnowskiego, M - Mlecz, B - Wilcze Jagody, G - Trawa, W - Wilk, F - Lis");
    }

    public void createOrganizm(Organizm org) {
        organizms.add(org);
        plansza[org.getY()][org.getX()] = org;
        if (org instanceof Human) {
            human = (Human) org;
        }
    }

    public boolean checkIfSomeonesHere(int y, int x) {
        return plansza[y][x] != null;
    }

    // Gettery i Settery
    public int getWidth() { return width; }
    public int getHeight() { return height; }
    public Organizm[][] getPlansza() { return plansza; }
    public void addLog(String message) { logs.add(message); }
    public void clearLogs() { logs.clear(); }
    public void incrementTurn() { turn++; }
}