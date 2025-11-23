// --- FUNKCJE OD ODTWARZANIA AUDIO (Czysty JS) ---
function toggleRap() {
    const audio_rap = document.getElementById("rap");
    const button = document.getElementById("rap_toggler");
    if (audio_rap.paused) {
        audio_rap.play();
        button.textContent = "Zatrzymaj";
    } else {
        audio_rap.pause();
        button.textContent = "Odtwórz";
    }
}

function toggleTrap() {
    const audio_trap = document.getElementById("trap");
    const button = document.getElementById("trap_toggler");
    if (audio_trap.paused) {
        audio_trap.play();
        button.textContent = "Zatrzymaj";
    } else {
        audio_trap.pause();
        button.textContent = "Odtwórz";
    }
}

// --- GŁÓWNA LOGIKA JS I WEB API ---
document.addEventListener("DOMContentLoaded", function() {
    
    // 1. WEB API (LocalStorage)
    // Sprawdzamy, czy w przeglądarce jest zapisane imię
    const savedName = localStorage.getItem("rap_username");
    const greetingMsg = document.getElementById("greeting-msg");

    if (savedName) {
        greetingMsg.textContent = "Witaj ponownie, " + savedName + "! Niech bass będzie z Tobą.";
    }

    // Obsługa przycisku "Zapamiętaj mnie"
    const saveBtn = document.getElementById("save-name-btn");
    if(saveBtn) {
        saveBtn.addEventListener("click", function() {
            const nameInput = document.getElementById("username-input").value;
            if (nameInput) {
                localStorage.setItem("rap_username", nameInput); // Zapis do Web API
                greetingMsg.textContent = "Zapisano! Witaj, " + nameInput + ".";
            } else {
                alert("Wpisz imię!");
            }
        });
    }

    // 2. MODYFIKACJA DRZEWA DOM (Dodawanie elementów do listy)
    const addSongBtn = document.getElementById("add-song-btn");
    if(addSongBtn) {
        addSongBtn.addEventListener("click", function() {
            const songInput = document.getElementById("song-input");
            const songValue = songInput.value;

            if (songValue) {
                // a) Tworzymy nowy element li
                const newLi = document.createElement("li");
                
                // b) Ustawiamy treść
                const textNode = document.createTextNode(songValue + " ");
                newLi.appendChild(textNode);

                // c) Dodajemy przycisk usuwania
                const deleteBtn = document.createElement("button");
                deleteBtn.textContent = "[X]";
                deleteBtn.style.color = "red";
                deleteBtn.style.marginLeft = "10px";
                deleteBtn.style.cursor = "pointer";
                deleteBtn.style.border = "none";
                deleteBtn.style.background = "transparent";
                
                // Obsługa usuwania
                deleteBtn.addEventListener("click", function() {
                    newLi.remove(); // Usunięcie elementu z drzewa DOM
                });

                newLi.appendChild(deleteBtn);

                // d) Dodajemy do listy ul
                document.getElementById("song-list").appendChild(newLi);

                // e) Czyścimy pole
                songInput.value = "";
                
                // f) Modyfikacja stylu
                newLi.style.color = "#1fd7e8"; 
            } else {
                alert("Wpisz tytuł utworu!");
            }
        });
    }
});

// --- 3. JQUERY I JQUERY UI (Wymogi projektowe) ---
// Kod musi być objęty $(document).ready() lub funkcją skróconą $(...)
$(function() {
    console.log("jQuery i jQuery UI załadowane!");

    // A) Inicjalizacja komponentu ACCORDION
    // Zamienia strukturę div > h3 > div na interaktywny akordeon
    $("#accordion").accordion({
        collapsible: true, // Można zwinąć wszystkie sekcje
        active: 0,         // Pierwsza sekcja otwarta na start (lub false dla zamkniętej)
        heightStyle: "content", // Dopasowanie wysokości do treści
        animate: 200
    });

    // B) Inicjalizacja komponentu DIALOG
    // Okienko dialogowe pojawiające się po krótkim czasie
    setTimeout(function() {
        $("#dialog-message").dialog({
            modal: true,    // Blokuje tło
            width: 400,
            buttons: {
                "OK, rozumiem": function() {
                    $(this).dialog("close");
                }
            },
            show: { effect: "fade", duration: 400 },
            hide: { effect: "fade", duration: 400 }
        });
    }, 1500); // Wyświetl po 1.5 sekundy
});