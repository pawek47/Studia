<section id="saved-photos">
    <h3>Twoje zapamiętane zdjęcia</h3>
    <p>Poniżej lista zdjęć, które odłożyłeś na później.</p>

    <?php if (empty($view_data['saved'])): ?>
        <p>Brak zapamiętanych zdjęć.</p>
        <p><a href="index.php?action=gallery">Wróć do galerii</a></p>
    <?php else: ?>
        
        <form action="index.php?action=remove_selected" method="POST">
            <table>
                <thead>
                    <tr>
                        <th>Wybierz</th>
                        <th>Miniatura</th>
                        <th>Tytuł</th>
                        <th>Ilość (np. odbitek)</th> </tr>
                </thead>
                <tbody>
                    <?php foreach ($view_data['saved'] as $id => $item): ?>
                        <tr>
                            <td style="text-align: center;">
                                <input type="checkbox" name="remove_ids[]" value="<?= $id ?>">
                            </td>
                            <td>
                                <img src="public/images/thumb_<?= $item['filename'] ?>" alt="Miniatura" style="width: 100px;">
                            </td>
                            <td><?= $item['title'] ?></td>
                            <td>
                                <input type="number" name="qty[<?= $id ?>]" value="<?= $item['quantity'] ?>" min="1" style="width: 60px;">
                            </td>
                        </tr>
                    <?php endforeach; ?>
                </tbody>
            </table>

            <div style="margin-top: 20px;">
                <button type="submit" class="primary_btn" style="background-color: #aa0000;">Usuń zaznaczone z zapamiętanych</button>
            </div>
        </form>

    <?php endif; ?>
</section>