function toggleRap() {
    const audio_rap = document.getElementById("rap");
    const button = document.getElementById("rap_toggler");
    if (!audio_rap) return; // Zabezpieczenie
    
    if (audio_rap.paused) {
        audio_rap.play();
        button.textContent = "Zatrzymaj Rap";
    } else {
        audio_rap.pause();
        button.textContent = "Odtwórz Rap";
    }
}

function toggleTrap() {
    const audio_trap = document.getElementById("trap");
    const button = document.getElementById("trap_toggler");
    if (!audio_trap) return;

    if (audio_trap.paused) {
        audio_trap.play();
        button.textContent = "Zatrzymaj Trap";
    } else {
        audio_trap.pause();
        button.textContent = "Odtwórz Trap";
    }
}

document.addEventListener("DOMContentLoaded", function() {
    // Akordeon tylko jeśli istnieje
    if ($("#accordion").length) {
        $("#accordion").accordion({
            collapsible: true, active: 0, heightStyle: "content", animate: 200
        });
    }

    // Personalizacja
    const savedName = localStorage.getItem("rap_username");
    const greetingMsg = document.getElementById("greeting-msg");
    if (savedName && greetingMsg) {
        greetingMsg.textContent = "Witaj ponownie, " + savedName + "!";
    }

    const saveBtn = document.getElementById("save-name-btn");
    if(saveBtn) {
        saveBtn.addEventListener("click", function() {
            const nameInput = document.getElementById("username-input").value;
            if (nameInput) {
                localStorage.setItem("rap_username", nameInput);
                if(greetingMsg) greetingMsg.textContent = "Zapisano! Witaj, " + nameInput + ".";
            } else {
                alert("Wpisz imię!");
            }
        });
    }

    // Playlista
    const addSongBtn = document.getElementById("add-song-btn");
    if(addSongBtn) {
        addSongBtn.addEventListener("click", function() {
            const songInput = document.getElementById("song-input");
            const songValue = songInput.value;
            if (songValue) {
                const newLi = document.createElement("li");
                newLi.textContent = songValue + " ";
                const deleteBtn = document.createElement("button");
                deleteBtn.textContent = "[X]";
                deleteBtn.style.color = "red";
                deleteBtn.style.marginLeft = "10px";
                deleteBtn.onclick = function() { newLi.remove(); };
                newLi.appendChild(deleteBtn);
                document.getElementById("song-list").appendChild(newLi);
                songInput.value = "";
            }
        });
    }
});