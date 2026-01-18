<?php

function get_db() {
    try {
        $client = new MongoDB\Client("mongodb://localhost:27017");
        return $client->selectDatabase('strefa_fana');
    } catch (Exception $e) {
        return null; 
    }
}

function create_thumbnail($src_path, $dest_path, $mime, $width, $height) {
    if (!function_exists('imagecreatefromjpeg')) {
        return false; 
    }

    if ($mime == 'image/jpeg') $src_img = imagecreatefromjpeg($src_path);
    elseif ($mime == 'image/png') $src_img = imagecreatefrompng($src_path);
    else return false;

    $thumb_img = imagecreatetruecolor($width, $height);
    imagecopyresampled($thumb_img, $src_img, 0, 0, 0, 0, $width, $height, imagesx($src_img), imagesy($src_img));
    
    if ($mime == 'image/jpeg') imagejpeg($thumb_img, $dest_path, 80);
    else imagepng($thumb_img, $dest_path);

    imagedestroy($src_img);
    imagedestroy($thumb_img);
    return true;
}

function process_upload($files, $post) {
    $upload_dir = 'public/images/';
    $allowed_types = ['image/jpeg', 'image/png'];
    $max_size = 1 * 1024 * 1024; 
    $messages = [];

    if ($files['image']['size'] > $max_size) $messages[] = "Plik jest za duży (max 1MB).";
    
    $finfo = finfo_open(FILEINFO_MIME_TYPE);
    $mime = finfo_file($finfo, $files['image']['tmp_name']);
    if (!in_array($mime, $allowed_types)) $messages[] = "Niedozwolony format.";

    if (!empty($messages)) return ['status' => 'error', 'msgs' => $messages];

    $ext = pathinfo($files['image']['name'], PATHINFO_EXTENSION);
    $filename = uniqid('img_') . '.' . $ext;
    $target_file = $upload_dir . $filename;
    $thumb_file = $upload_dir . 'thumb_' . $filename;
    $watermark_text = $post['watermark'] ?? 'Strefa Fana';

    create_thumbnail($files['image']['tmp_name'], $thumb_file, $mime, 200, 125);

    if ($mime == 'image/jpeg') $src_img = imagecreatefromjpeg($files['image']['tmp_name']);
    else $src_img = imagecreatefrompng($files['image']['tmp_name']);
    
    $color = imagecolorallocate($src_img, 255, 255, 255);
    imagestring($src_img, 5, 10, 10, $watermark_text, $color);
    
    if ($mime == 'image/jpeg') imagejpeg($src_img, $target_file, 90);
    else imagepng($src_img, $target_file);
    imagedestroy($src_img);

    $db = get_db();
    if ($db) {
        $photo_data = [
            'filename' => $filename,
            'title' => htmlspecialchars($post['title']),
            'upload_date' => new MongoDB\BSON\UTCDateTime()
        ];

        if (isset($_SESSION['user_id'])) {
            $photo_data['author'] = $_SESSION['user_login']; 
            $photo_data['user_id'] = $_SESSION['user_id'];
            $photo_data['privacy'] = (isset($post['privacy']) && $post['privacy'] === 'private') ? 'private' : 'public';
        } else {
            $photo_data['author'] = htmlspecialchars($post['author']);
            $photo_data['user_id'] = null;
            $photo_data['privacy'] = 'public';
        }

        $db->photos->insertOne($photo_data);
    }

    return ['status' => 'ok', 'msg' => "Zdjęcie przesłane!"];
}

function search_photos($query) {
    $db = get_db();
    if (!$db || empty($query)) return [];

    $filter = [
        'title' => ['$regex' => $query, '$options' => 'i'],
        '$or' => [
            ['privacy' => 'public'],
            ['privacy' => 'private', 'user_id' => isset($_SESSION['user_id']) ? $_SESSION['user_id'] : 'brak']
        ]
    ];

    $cursor = $db->photos->find($filter, ['limit' => 10]);
    return $cursor->toArray();
}

function get_gallery_images($page = 1, $per_page = 3) {
    $db = get_db();
    $images = [];
    $total_pages = 1;

    if ($db) {
        $filter = [
            '$or' => [
                ['privacy' => 'public'],
                [
                    'privacy' => 'private',
                    'user_id' => isset($_SESSION['user_id']) ? $_SESSION['user_id'] : 'brak'
                ]
            ]
        ];

        $total_count = $db->photos->count($filter);
        $total_pages = ceil($total_count / $per_page);
        $offset = ($page - 1) * $per_page;

        $cursor = $db->photos->find($filter, [
            'limit' => $per_page,
            'skip' => $offset,
            'sort' => ['upload_date' => -1]
        ]);
        
        foreach ($cursor as $doc) {
            $images[] = [
                'id' => (string)$doc['_id'],
                'filename' => $doc['filename'],
                'title' => $doc['title'],
                'author' => $doc['author'],
                'privacy' => $doc['privacy'] ?? 'public'
            ];
        }
    }
    
    return ['images' => $images, 'pages' => $total_pages, 'current' => $page];
}


function save_selected_photos($selected_ids) {
    if (!isset($_SESSION['saved_photos'])) {
        $_SESSION['saved_photos'] = [];
    }

    $db = get_db();
    if (!$db) return;

    foreach ($selected_ids as $id) {
        if (!isset($_SESSION['saved_photos'][$id])) {
            try {
                $photo = $db->photos->findOne(['_id' => new MongoDB\BSON\ObjectId($id)]);
                if ($photo) {
                    $_SESSION['saved_photos'][$id] = [
                        'id' => $id,
                        'filename' => $photo['filename'],
                        'title' => $photo['title'],
                        'quantity' => 1 
                    ];
                }
            } catch (Exception $e) { continue; }
        }
    }
}

function update_saved_quantities($quantities) {
    if (isset($_SESSION['saved_photos'])) {
        foreach ($quantities as $id => $qty) {
            if (isset($_SESSION['saved_photos'][$id])) {
                $_SESSION['saved_photos'][$id]['quantity'] = max(1, (int)$qty);
            }
        }
    }
}

function remove_selected_photos($ids_to_remove) {
    if (isset($_SESSION['saved_photos'])) {
        foreach ($ids_to_remove as $id) {
            unset($_SESSION['saved_photos'][$id]);
        }
    }
}

function get_saved_photos() {
    return $_SESSION['saved_photos'] ?? [];
}


function register_user($post, $files) {
    $db = get_db();
    if (!$db) return ['status' => 'error', 'msg' => 'Brak połączenia z bazą.'];

    $login = $post['login'];
    $email = $post['email'];
    $pass = $post['pass'];
    $pass