import psycopg2
import json

DB_CONFIG = {
    'dbname': 'RecepiesDB',
    'user': 'postgres',
    'password': '1',
    'host': 'localhost',
    'port': '5432'
}

def create_connection():
    return psycopg2.connect(**DB_CONFIG)

def import_recepies_from_json(file_path):

    try: 
        conn = create_connection()
    except:
        print("Произошла ошибка подключения. Проверьте состояние сервера.")
        return
    
    with conn:
        with conn.cursor() as cur:
            with open(file_path, 'r', encoding='utf-8') as f:
                recepies = json.load(f)
            
            for recepie in recepies:
                cur.execute("""
                    INSERT INTO recepies (id, issue_id, url, title, ingredients, steps, image_url)
                    VALUES (%s, %s, %s, %s, %s::jsonb, %s::jsonb, %s)
                """, (
                    recepie.get('id'),
                    recepie.get('issue_id'),
                    recepie.get('url'),
                    recepie.get('title'),
                    json.dumps(recepie.get('ingredients')),
                    json.dumps(recepie.get('steps')),
                    recepie.get('image_url')
                ))
            
            conn.commit()
            print("Импорт рецептов успешно завершён.")

if __name__ == "__main__":
    import_recepies_from_json("D:/LABS/aa_lab_05/code/output/recepies.json")
