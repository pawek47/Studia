<section id="saved-photos">
    <h3>Twoje zapamiętane zdjęcia</h3>
    <p>Możesz tutaj zmienić liczbę odbitek lub usunąć zdjęcia.</p>

    <?php if (empty($view_data['saved'])): ?>
        <p>Brak zapamiętanych zdjęć.</p>
        <p><a href="index.php?action=gallery">Wróć do galerii</a></p>
    <?php else: ?>
        
        <form action="index.php?action=cart_action" method="POST">
            <table style="width: 100%; border-collapse: collapse;">
                <thead>
                    <tr style="border-bottom: 1px solid #444;">
                        <th style="padding: 10px;">Usuń</th>
                        <th style="padding: 10px;">Miniatura</th>
                        <th style="padding: 10px;">Tytuł</th>
                        <th style="padding: 10px;">Ilość (szt.)</th> 
                    </tr>
                </thead>
                <tbody>
                    <?php foreach ($view_data['saved'] as $id => $item): ?>
                        <tr>
                            <td style="text-align: center;">
                                <input type="checkbox" name="remove_ids[]" value="<?= $id ?>">
                            </td>
                            <td style="text-align: center; padding: 10px;">
                                <img src="public/images/thumb_<?= $item['filename'] ?>" alt="Miniatura" style="width: 100px;">
                            </td>
                            <td style="text-align: center;"><?= $item['title'] ?></td>
                            <td style="text-align: center;">
                                <input type="number" name="qty[<?= $id ?>]" value="<?= $item['quantity'] ?>" min="1" style="width: 60px; padding: 5px;">
                            </td>
                        </tr>
                    <?php endforeach; ?>
                </tbody>
            </table>

            <div style="margin-top: 20px; display: flex; gap: 10px; justify-content: flex-end;">
                <button type="submit" name="do_update" class="primary_btn" style="background-color: #2196F3;">Zaktualizuj ilości</button>
                <button type="submit" name="do_remove" class="primary_btn" style="background-color: #aa0000;">Usuń zaznaczone</button>
            </div>
        </form>

    <?php endif; ?>
</section>