<section id="search-section">
    <h3>Wyszukiwarka Zdjęć (AJAX)</h3>
    <p>Wpisz fragment tytułu, aby wyszukać dynamicznie.</p>

    <input type="text" id="search-input" placeholder="Wpisz tytuł..." style="width: 300px; padding: 10px;">

    <div id="search-results" style="margin-top: 20px; border-top: 1px solid #444; padding-top: 10px;">
        </div>
</section>

<script>
document.getElementById('search-input').addEventListener('keyup', function() {
    let query = this.value;

    // [cite: 143] Wysyłanie zapytania asynchronicznego (AJAX)
    if (query.length > 0) {
        fetch('index.php?action=search_ajax&query=' + encodeURIComponent(query))
            .then(response => response.text()) // Oczekujemy HTML (text)
            .then(html => {
                // [cite: 145] Wyświetlanie wyników
                document.getElementById('search-results').innerHTML = html;
            });
    } else {
        document.getElementById('search-results').innerHTML = '';
    }
});
</script>