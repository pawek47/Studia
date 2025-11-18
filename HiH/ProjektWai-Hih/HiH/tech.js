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
		}
		else {
			audio_trap.pause();
			button.textContent = "Odtwórz";
		}
	}
	document.addEventListener("DOMContentLoaded", function() {
    
    // 1. WEB API (LocalStorage)
    // Sprawdzamy, czy w przeglądarce jest zapisane imię
    const savedName = localStorage.getItem("rap_username");
    const greetingMsg = document.getElementById("greeting-msg");

    if (savedName) {
        greetingMsg.textContent = "Witaj ponownie, " + savedName + "! Niech bass będzie z Tobą.";
    }

    // Obsługa przycisku "Zapamiętaj mnie"
    document.getElementById("save-name-btn").addEventListener("click", function() {
        const nameInput = document.getElementById("username-input").value;
        if (nameInput) {
            localStorage.setItem("rap_username", nameInput); // Zapis do Web API
            greetingMsg.textContent = "Zapisano! Witaj, " + nameInput + ".";
        } else {
            alert("Wpisz imię!");
        }
    });

    // 2. MODYFIKACJA DRZEWA DOM (Dodawanie elementów do listy)
    // Wymóg: document.createElement, appendChild
    document.getElementById("add-song-btn").addEventListener("click", function() {
        const songInput = document.getElementById("song-input");
        const songValue = songInput.value;

        if (songValue) {
            // a) Tworzymy nowy element li
            const newLi = document.createElement("li");
            
            // b) Ustawiamy mu treść (tekst + przycisk usuwania)
            // UWAGA: W instrukcji jest prośba o createTextNode lub textContent, unikamy innerHTML dla całego bloku jeśli to możliwe,
            // ale dla prostoty wstawimy tekst, a przycisk dodamy osobno metodami DOM.
            
            const textNode = document.createTextNode(songValue + " ");
            newLi.appendChild(textNode);

            // Dodajemy przycisk usuwania (Modyfikacja DOM - usuwanie)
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

            // c) Dodajemy do listy ul
            document.getElementById("song-list").appendChild(newLi);

            // d) Czyścimy pole
            songInput.value = "";
            
            // e) Mała modyfikacja stylu istniejącego elementu (Wymóg: modyfikacja stylu)
            newLi.style.color = "#1fd7e8"; // Kolor cyjanowy dla nowych
        } else {
            alert("Wpisz tytuł utworu!");
        }
    });
});