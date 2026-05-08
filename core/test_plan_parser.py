import re
import os
import zipfile
import xml.etree.ElementTree as ET

class TestPlanParser:
    def __init__(self, docx_path):
        self.docx_path = docx_path

    def _extract_text_from_docx(self):
        """Extract plain text from docx file without external dependencies like python-docx."""
        try:
            doc = zipfile.ZipFile(self.docx_path)
            root = ET.fromstring(doc.read('word/document.xml'))
            text_blocks = []
            for node in root.iter():
                if node.tag.endswith('}t') and node.text:
                    text_blocks.append(node.text.strip())
            return '\n'.join([t for t in text_blocks if t])
        except Exception as e:
            print(f"Error reading docx: {e}")
            return ""

    def parse_blocks(self):
        full_text = self._extract_text_from_docx()
        blocks = []
        
        # Split by "Test Method"
        raw_sections = re.split(r'(?i)Test Method\s*\n', full_text)
        
        for i in range(len(raw_sections) - 1):
            # Extract the actual content chunk
            content_chunk = raw_sections[i][-100:] + " Test Method\n" + raw_sections[i+1][:2000]
            
            # Extract a clean name
            header_search = re.search(r'([A-Za-z0-9_ ]{10,50})$', raw_sections[i])
            if header_search:
                clean_name = re.sub(r'[^a-zA-Z0-9]', '_', header_search.group(1)).strip('_')
            else:
                clean_name = f"Test_Block_{i}"
                
            reuse = False
            if 'use already generated code' in content_chunk.lower():
                reuse = True
                
            # Filter out Table of Contents noise and grab actual tests
            if "..." not in clean_name and "TOC" not in clean_name and len(clean_name) > 3:
                blocks.append({
                    'name': clean_name,
                    'content': content_chunk,
                    'reuse_code': reuse
                })
                
        # Deduplicate blocks with the exact same name to avoid overwriting files endlessly
        unique_blocks = []
        seen_names = set()
        for b in blocks:
            if b['name'] not in seen_names:
                unique_blocks.append(b)
                seen_names.add(b['name'])

        return unique_blocks

if __name__ == "__main__":
    pass
