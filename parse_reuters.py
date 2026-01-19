import os
import re

input_dir = "reuters21578"
output_dir = "corpus"

os.makedirs(output_dir, exist_ok=True)

doc_id = 0

for filename in os.listdir(input_dir):
    if not filename.endswith(".sgm"):
        continue

    with open(os.path.join(input_dir, filename), encoding="latin-1") as f:
        text = f.read()

    # extract each REUTERS document
    docs = re.findall(r"<REUTERS.*?>(.*?)</REUTERS>", text, re.S)

    for doc in docs:
        title = re.search(r"<TITLE>(.*?)</TITLE>", doc, re.S)
        body  = re.search(r"<BODY>(.*?)</BODY>", doc, re.S)

        content = ""
        if title:
            content += title.group(1) + "\n"
        if body:
            content += body.group(1)

        content = content.strip()
        if not content:
            continue

        doc_id += 1
        out_path = os.path.join(output_dir, f"doc{doc_id:05d}.txt")

        with open(out_path, "w", encoding="utf-8") as out:
            out.write(content)

print(f"Extracted {doc_id} documents")
