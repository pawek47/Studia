#!/bin/bash
#I did use GenAI only for support
# Autor: Paweł Lipiak, s208448
# Wersja: 1.0.0

VERSION="1.0.0"
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# Wczytaj bibliotekę funkcji
source "$SCRIPT_DIR/game_lib.sh"

CONFIG_FILE="$SCRIPT_DIR/mastermind.conf"
MAX_ATTEMPTS=10
HISTORY_FILE="$HOME/.mastermind_history"
RANKING_FILE="$HOME/.mastermind_ranking"
USE_ZENITY=false
DIGIT_COUNT=4

load_config() {
    if [[ -f "$CONFIG_FILE" ]]; then
        # Bezpieczne wczytanie tylko znanych kluczy
        while IFS='=' read -r key value; do
            [[ "$key" =~ ^#.*$ || -z "$key" ]] && continue
            key="${key// /}"
            value="${value// /}"
            case "$key" in
                MAX_ATTEMPTS)  MAX_ATTEMPTS="$value"  ;;
                HISTORY_FILE)  HISTORY_FILE="${value/\~/$HOME}" ;;
                RANKING_FILE)  RANKING_FILE="${value/\~/$HOME}" ;;
                USE_ZENITY)    USE_ZENITY="$value"    ;;
                DIGIT_COUNT)   DIGIT_COUNT="$value"   ;;
            esac
        done < "$CONFIG_FILE"
    fi
}

save_config() {
    cat > "$CONFIG_FILE" <<EOF
# Plik konfiguracyjny Mastermind
MAX_ATTEMPTS=$MAX_ATTEMPTS
HISTORY_FILE=$HISTORY_FILE
RANKING_FILE=$RANKING_FILE
USE_ZENITY=$USE_ZENITY
DIGIT_COUNT=$DIGIT_COUNT
EOF
    echo "Konfiguracja zapisana do: $CONFIG_FILE"
}

usage() {
    cat <<EOF
Użycie: $(basename "$0") [OPCJE]

Gra Mastermind - odgadnij ${DIGIT_COUNT}-cyfrową liczbę!

OPCJE:
  -h            Wyświetl tę pomoc
  -v            Wyświetl wersję programu
  -z            Uruchom interfejs graficzny (Zenity)
  -c PLIK       Użyj podanego pliku konfiguracyjnego
  -s            Zapisz aktualną konfigurację do pliku
  -r            Wyświetl ranking i zakończ

ZASADY:
  Skrypt generuje losową ${DIGIT_COUNT}-cyfrową liczbę.
  Po każdej próbie otrzymujesz wskazówki:
    [Trafione]  - cyfra na właściwym miejscu
    [Przestawione] - cyfra istnieje, ale na złym miejscu
  Masz $MAX_ATTEMPTS prób na odgadnięcie liczby.

PRZYKŁAD:
  $(basename "$0")        # tryb terminalowy
  $(basename "$0") -z     # tryb graficzny (Zenity)
  $(basename "$0") -c /etc/mastermind.conf

Więcej informacji: man mastermind
EOF
}

load_config

while getopts ":hvzc:sr" opt; do
    case $opt in
        h) usage; exit 0 ;;
        v) echo "Mastermind v$VERSION"; exit 0 ;;
        z) USE_ZENITY=true ;;
        c) CONFIG_FILE="$OPTARG"; load_config ;;
        s) save_config; exit 0 ;;
        r) show_ranking; exit 0 ;;
        :) echo "Opcja -$OPTARG wymaga argumentu." >&2; exit 1 ;;
        \?) echo "Nieznana opcja: -$OPTARG" >&2; usage; exit 1 ;;
    esac
done

if $USE_ZENITY; then
    if ! command -v zenity &>/dev/null; then
        echo "Błąd: Zenity nie jest zainstalowane. Uruchamiam tryb terminalowy." >&2
        USE_ZENITY=false
        play_terminal
    else
        play_zenity
    fi
else
    play_terminal
fi
