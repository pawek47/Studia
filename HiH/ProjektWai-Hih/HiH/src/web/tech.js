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

document.addEventListener("DOMContentLoaded", function() {
    
    const savedName = localStorage.getItem("rap_username");
    const greetingMsg = document.getElementById("greeting-msg");

    if (savedName) {
        greetingMsg.textContent = "Witaj ponownie, " + savedName + "! Niech bass będzie z Tobą.";
    }

    const saveBtn = document.getElementById("save-name-btn");
    if(saveBtn) {
        saveBtn.addEventListener("click", function() {
            const nameInput = document.getElementById("username-input").value;
            if (nameInput) {
                localStorage.setItem("rap_username", nameInput);
                greetingMsg.textContent = "Zapisano! Witaj, " + nameInput + ".";
            } else {
                alert("Wpisz imię!");
            }
        });
    }

    const addSongBtn = document.getElementById("add-song-btn");
    if(addSongBtn) {
        addSongBtn.addEventListener("click", function() {
            const songInput = document.getElementById("song-input");
            const songValue = songInput.value;

            if (songValue) {
                const newLi = document.createElement("li");
                
                const textNode = document.createTextNode(songValue + " ");
                newLi.appendChild(textNode);

                const deleteBtn = document.createElement("button");
                deleteBtn.textContent = "[X]";
                deleteBtn.style.color = "red";
                deleteBtn.style.marginLeft = "10px";
                deleteBtn.style.cursor = "pointer";
                deleteBtn.style.border = "none";
                deleteBtn.style.background = "transparent";
                
                deleteBtn.addEventListener("click", function() {
                    newLi.remove(); 
                });

                newLi.appendChild(deleteBtn);

                document.getElementById("song-list").appendChild(newLi);

                songInput.value = "";
                
                newLi.style.color = "#1fd7e8"; 
            } else {
                alert("Wpisz tytuł utworu!");
            }
        });
    }
});

$(function() {
    console.log("jQuery i jQuery UI załadowane!");

    $("#accordion").accordion({
        collapsible: true, 
        active: 0,         
        heightStyle: "content", 
        animate: 200
    });

    setTimeout(function() {
        $("#dialog-message").dialog({
            modal: true,    
            width: 400,
            buttons: {
                "OK, rozumiem": function() {
                    $(this).dialog("close");
                }
            },
            show: { effect: "fade", duration: 400 },
            hide: { effect: "fade", duration: 400 }
        });
    }, 1500); 
});