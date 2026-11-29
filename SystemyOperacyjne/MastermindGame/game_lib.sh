#!/bin/bash
#logika gry

generate_number() {
    local num=""
    for ((i = 0; i < DIGIT_COUNT; i++)); do
        num="${num}$((RANDOM % 10))"
    done
    echo "$num"
}

check_guess() {
    local secret="$1"
    local guess="$2"
    local bulls=0
    local cows=0
    local used_secret=()
    local used_guess=()

    for ((i = 0; i < DIGIT_COUNT; i++)); do
        if [[ "${secret:$i:1}" == "${guess:$i:1}" ]]; then
            ((bulls++))
            used_secret[$i]=1
            used_guess[$i]=1
        fi
    done

    for ((i = 0; i < DIGIT_COUNT; i++)); do
        [[ "${used_guess[$i]}" == "1" ]] && continue
        for ((j = 0; j < DIGIT_COUNT; j++)); do
            [[ "${used_secret[$j]}" == "1" ]] && continue
            if [[ "${guess:$i:1}" == "${secret:$j:1}" ]]; then
                ((cows++))
                used_secret[$j]=1
                break
            fi
        done
    done

    echo "$bulls $cows"
}

validate_guess() {
    local guess="$1"
    if [[ ! "$guess" =~ ^[0-9]+$ ]]; then
        echo "Błąd: Wprowadź tylko cyfry!"
        return 1
    fi
    if [[ ${#guess} -ne $DIGIT_COUNT ]]; then
        echo "Błąd: Liczba musi mieć dokładnie $DIGIT_COUNT cyfry!"
        return 1
    fi
    return 0
}

save_to_history() {
    local player="$1"
    local secret="$2"
    local attempts="$3"
    local won="$4"
    local date
    date=$(date '+%Y-%m-%d %H:%M')

    mkdir -p "$(dirname "$HISTORY_FILE")"
    echo "$date | Gracz: $player | Liczba: $secret | Próby: $attempts | Wynik: $won" \
        >> "$HISTORY_FILE"
}

save_to_ranking() {
    local player="$1"
    local attempts="$2"

    mkdir -p "$(dirname "$RANKING_FILE")"
    echo "$attempts $player" >> "$RANKING_FILE"
}

show_ranking() {
    echo ""
    echo "╔══════════════════════════════════════════════════╗"
    echo "║              🏆  RANKING GRACZY  🏆              ║"
    echo "╠══════════════════════════════════════════════════╣"
    printf "║ %-4s %-30s %-8s ║\n" "Poz." "Gracz" "Próby"
    echo "╠══════════════════════════════════════════════════╣"

    if [[ ! -f "$RANKING_FILE" ]] || [[ ! -s "$RANKING_FILE" ]]; then
        echo "║         Brak wyników. Zagraj pierwszy!           ║"
    else
        local pos=1
        sort -n "$RANKING_FILE" | head -10 | while read -r attempts player; do
            printf "║ %-4s %-30s %-8s ║\n" "${pos}." "$player" "$attempts"
            ((pos++))
        done
    fi

    echo "╚══════════════════════════════════════════════════╝"
    echo ""
}

show_history() {
    echo ""
    echo "═══════════════ HISTORIA GIE ════════════════"
    if [[ ! -f "$HISTORY_FILE" ]] || [[ ! -s "$HISTORY_FILE" ]]; then
        echo "  Brak historii."
    else
        tail -20 "$HISTORY_FILE"
    fi
    echo "═════════════════════════════════════════════"
    echo ""
}

draw_hint_bar() {
    local bulls="$1"
    local cows="$2"
    local hint=""
    for ((i = 0; i < bulls; i++)); do hint+="🟢"; done
    for ((i = 0; i < cows; i++)); do hint+="🟡"; done
    local empty=$(( DIGIT_COUNT - bulls - cows ))
    for ((i = 0; i < empty; i++)); do hint+="⚫"; done
    echo "$hint"
}

play_terminal() {
    clear
    echo "╔══════════════════════════════════════════════════╗"
    echo "║          🎯  MASTERMIND  🎯                      ║"
    echo "║  Odgadnij ${DIGIT_COUNT}-cyfrową liczbę w max $MAX_ATTEMPTS próbach!    ║"
    echo "╚══════════════════════════════════════════════════╝"
    echo ""

    # Podaj imię gracza
    read -rp "Podaj swoje imię: " player_name
    [[ -z "$player_name" ]] && player_name="Anonim"

    local secret
    secret=$(generate_number)
    local attempt=0
    local won=false
    local history_lines=()

    echo ""
    echo "Liczba została wygenerowana. Powodzenia, $player_name!"
    echo "Wpisz 'koniec' aby zakończyć grę, 'ranking' aby zobaczyć wyniki."
    echo ""

    while (( attempt < MAX_ATTEMPTS )); do
        local remaining=$(( MAX_ATTEMPTS - attempt - 1 ))
        local remaining_label
        if (( remaining == 0 )); then
            remaining_label="⚠️  ostatnia próba!"
        else
            remaining_label="pozostało: $remaining"
        fi

      
        clear
        echo "╔══════════════════════════════════════════════════╗"
        echo "║          🎯  MASTERMIND  🎯   Gracz: $player_name"
        echo "╚══════════════════════════════════════════════════╝"
        echo ""

       
        if (( ${#history_lines[@]} > 0 )); then
            for line in "${history_lines[@]}"; do
                echo "  $line"
            done
            echo ""
        fi

        echo "── Próba $((attempt + 1)) / $MAX_ATTEMPTS ($remaining_label) ──────────────────"
        echo ""
        echo "  💡 Wskazówka: 🟢 = dobra cyfra NA dobrym miejscu"
        echo "                🟡 = dobra cyfra na ZŁY miejscu"
        echo "  Wpisz 'ranking', 'historia' lub 'koniec' zamiast liczby."
        echo ""

        read -rp "Twoja propozycja (${DIGIT_COUNT} cyfry): " guess

       
        case "$guess" in
            koniec|quit|exit)
                echo "Rezygnujesz. Tajemnicza liczba to: $secret"
                save_to_history "$player_name" "$secret" "$attempt" "REZYGNACJA"
                return
                ;;
            ranking)
                show_ranking
                read -rp "Naciśnij Enter, aby kontynuować..."
                continue
                ;;
            historia)
                show_history
                read -rp "Naciśnij Enter, aby kontynuować..."
                continue
                ;;
        esac

       
        local err
        err=$(validate_guess "$guess")
        if [[ $? -ne 0 ]]; then
            echo "$err"
            sleep 1
            continue
        fi

        ((attempt++))

       
        local result
        result=$(check_guess "$secret" "$guess")
        local bulls cows
        read -r bulls cows <<< "$result"

        local hint_bar
        hint_bar=$(draw_hint_bar "$bulls" "$cows")
        local log_line="Próba $attempt: [$guess]  $hint_bar  Trafione: $bulls  Przestawione: $cows"
        history_lines+=("$log_line")

        echo ""
        echo "  Wynik: $hint_bar"
        echo "  ✅ Trafione (dobra cyfra, DOBRE miejsce):  $bulls"
        echo "  🔄 Przestawione (dobra cyfra, ZŁE miejsce): $cows"
        echo ""
        sleep 1.5

        if (( bulls == DIGIT_COUNT )); then
            won=true
            break
        fi
    done

    
    echo "╔══════════════════════════════════════════════════╗"
    if $won; then
        echo "║  🎉 WYGRAŁEŚ! Liczba: $secret   w $attempt próbach!  ║"
        save_to_ranking "$player_name" "$attempt"
    else
        echo "║  😢 PRZEGRAŁEŚ! Tajemnicza liczba to: $secret       ║"
    fi
    echo "╚══════════════════════════════════════════════════╝"

    save_to_history "$player_name" "$secret" "$attempt" "$(if $won; then echo WYGRANA; else echo PRZEGRANA; fi)"

    echo ""
    show_ranking

    read -rp "Zagrać jeszcze raz? [t/n]: " again
    if [[ "$again" =~ ^[tTyY] ]]; then
        play_terminal
    fi
}

play_zenity() {
    local player_name
    player_name=$(zenity --entry \
        --title="Mastermind" \
        --text="Podaj swoje imię:" \
        --entry-text="Gracz" 2>/dev/null)
    [[ $? -ne 0 ]] && exit 0
    [[ -z "$player_name" ]] && player_name="Anonim"

    local secret
    secret=$(generate_number)
    local attempt=0
    local won=false
    local history_text="Próba | Liczba | 🟢Trafione | 🟡Przestawione\n"
    history_text+="──────────────────────────────\n"

    while (( attempt < MAX_ATTEMPTS )); do
        local remaining=$(( MAX_ATTEMPTS - attempt ))

        
        local action
        action=$(zenity --list \
            --title="Mastermind - $player_name" \
            --text="Próba $((attempt+1))/$MAX_ATTEMPTS | Pozostało: $remaining\n\n$history_text" \
            --column="Akcja" \
            "Podaj propozycję" "Pokaż ranking" "Zakończ grę" \
            --width=500 --height=400 2>/dev/null)

        case "$action" in
            "Pokaż ranking")
                local ranking_text="🏆 RANKING GRACZY 🏆\n\n"
                if [[ -f "$RANKING_FILE" ]] && [[ -s "$RANKING_FILE" ]]; then
                    local pos=1
                    while read -r att pl dt tm; do
                        ranking_text+="${pos}. $pl - $att prób ($dt $tm)\n"
                        ((pos++))
                    done < <(sort -n "$RANKING_FILE" | head -10)
                else
                    ranking_text+="Brak wyników."
                fi
                zenity --info --title="Ranking" --text="$ranking_text" \
                    --width=400 2>/dev/null
                continue
                ;;
            "Zakończ grę"|"")
                zenity --info --title="Mastermind" \
                    --text="Rezygnujesz!\nTajemnicza liczba to: $secret" 2>/dev/null
                save_to_history "$player_name" "$secret" "$attempt" "REZYGNACJA"
                return
                ;;
        esac

       
        local guess
        guess=$(zenity --entry \
            --title="Mastermind - Próba $((attempt+1))/$MAX_ATTEMPTS" \
            --text="Podaj ${DIGIT_COUNT}-cyfrową liczbę:\n\n${history_text}" \
            --width=500 2>/dev/null)
        [[ $? -ne 0 ]] && continue

  
        local err
        err=$(validate_guess "$guess" 2>&1)
        if [[ $? -ne 0 ]]; then
            zenity --error --title="Błąd" --text="$err" 2>/dev/null
            continue
        fi

        ((attempt++))

       
        local result
        result=$(check_guess "$secret" "$guess")
        local bulls cows
        read -r bulls cows <<< "$result"

        local hint_bar
        hint_bar=$(draw_hint_bar "$bulls" "$cows")
        history_text+="  $attempt     |  $guess  |     $bulls      |       $cows\n"

        if (( bulls == DIGIT_COUNT )); then
            won=true
            break
        fi

        # Podgląd wskazówki
        zenity --info \
            --title="Wynik próby $attempt" \
            --text="${hint_bar}\n\n✅ Trafione: $bulls\n🔄 Przestawione: $cows\n\nOstal próby: $(( MAX_ATTEMPTS - attempt ))" \
            --width=300 2>/dev/null
    done

    if $won; then
        zenity --info --title="🎉 WYGRAŁEŚ!" \
            --text="Brawo, $player_name!\nOdgadłeś liczbę $secret w $attempt próbach!" \
            --width=350 2>/dev/null
        save_to_ranking "$player_name" "$attempt"
    else
        zenity --warning --title="😢 Przegrana" \
            --text="Niestety, $player_name!\nTajemnicza liczba to: $secret" \
            --width=350 2>/dev/null
    fi

    save_to_history "$player_name" "$secret" "$attempt" \
        "$(if $won; then echo WYGRANA; else echo PRZEGRANA; fi)"

    zenity --question --title="Mastermind" \
        --text="Zagrać jeszcze raz?" --width=250 2>/dev/null
    if [[ $? -eq 0 ]]; then
        play_zenity
    fi
}
