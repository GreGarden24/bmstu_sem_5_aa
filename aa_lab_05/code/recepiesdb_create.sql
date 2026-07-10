CREATE TABLE IF NOT EXISTS recepies (
    id INT PRIMARY KEY,
    issue_id INT,
    url TEXT,
    title VARCHAR(100),
    ingredients JSONB,
    steps JSONB,
    image_url TEXT
);
