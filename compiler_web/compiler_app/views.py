import os
import subprocess
import tempfile
import json
from django.shortcuts import render
from django.http import JsonResponse
from django.conf import settings
from django.views.decorators.csrf import ensure_csrf_cookie


@ensure_csrf_cookie
def index(request):
    """Main page with code editor"""
    return render(request, 'compiler_app/index.html')


def examples(request):
    """Load example files"""
    examples_dir = os.path.join(settings.BASE_DIR.parent, 'examples')
    examples_data = {}
    
    if os.path.exists(examples_dir):
        # Prioritize .c files, but also include .unn for backward compatibility
        c_files = []
        unn_files = []
        
        for filename in sorted(os.listdir(examples_dir)):
            filepath = os.path.join(examples_dir, filename)
            if filename.endswith('.c'):
                c_files.append((filename, filepath))
            elif filename.endswith('.unn'):
                unn_files.append((filename, filepath))
        
        # Add C files first
        for filename, filepath in c_files:
            try:
                with open(filepath, 'r') as f:
                    examples_data[filename] = f.read()
            except Exception as e:
                pass
        
        # Then add .unn files if needed
        for filename, filepath in unn_files:
            try:
                with open(filepath, 'r') as f:
                    examples_data[filename] = f.read()
            except Exception as e:
                pass
    
    return JsonResponse(examples_data)


def compile_code(request):
    """Analyze the provided code and return visualization data"""
    if request.method != 'POST':
        return JsonResponse({'error': 'Only POST requests allowed'}, status=405)
    
    code = request.POST.get('code', '')
    if not code:
        return JsonResponse({'error': 'No code provided'}, status=400)
    
    # Create temporary files
    temp_dir = settings.TEMP_DIR
    input_file = os.path.join(temp_dir, 'input.unn')
    
    result = {
        'success': False,
        'errors': [],
        'warnings': [],
        'lexical_analysis': {
            'tokens': [],
            'token_count': 0
        },
        'syntax_analysis': {
            'ast': None,
            'parse_success': False
        },
        'semantic_analysis': {
            'variables': [],
            'scopes': [],
            'errors': []
        }
    }
    
    try:
        # Write input code to file
        with open(input_file, 'w') as f:
            f.write(code)
        
        # Check if analyzer exists
        analyzer_path = settings.ANALYZER_PATH
        if not os.path.exists(analyzer_path):
            result['errors'].append(f'Analyzer not found at {analyzer_path}. Please run ./build_analyzer_cpp.sh first.')
            return JsonResponse(result)
        
        # Write input code to file with .c extension for C/C++ analyzer
        input_file_c = os.path.join(temp_dir, 'input.c')
        with open(input_file_c, 'w') as f:
            f.write(code)
        
        # Run the analyzer
        original_cwd = os.getcwd()
        try:
            os.chdir(temp_dir)
            
            # Run analyzer with .c file
            analyze_cmd = [analyzer_path, os.path.abspath(input_file_c)]
            analyze_process = subprocess.run(
                analyze_cmd,
                capture_output=True,
                text=True,
                timeout=10
            )
            
            if analyze_process.returncode != 0:
                result['errors'].append(f'Analysis failed: {analyze_process.stderr}')
                if analyze_process.stdout:
                    result['errors'].append(f'Output: {analyze_process.stdout}')
                return JsonResponse(result)
            
            # Parse the output - tokens come first, then AST after "---AST---"
            output = analyze_process.stdout
            if '---AST---' in output:
                tokens_json_str, ast_json_str = output.split('---AST---', 1)
                tokens_json_str = tokens_json_str.strip()
                ast_json_str = ast_json_str.strip()
                
                # Parse tokens JSON
                try:
                    tokens_data = json.loads(tokens_json_str)
                    result['lexical_analysis']['tokens'] = tokens_data.get('tokens', [])
                    result['lexical_analysis']['token_count'] = len(result['lexical_analysis']['tokens'])
                except json.JSONDecodeError as e:
                    result['errors'].append(f'Failed to parse tokens JSON: {str(e)}')
                    result['errors'].append(f'Tokens output: {tokens_json_str[:200]}')
                
                # Parse AST JSON
                try:
                    ast_data = json.loads(ast_json_str)
                    result['syntax_analysis']['ast'] = ast_data.get('ast', None)
                    result['syntax_analysis']['parse_success'] = result['syntax_analysis']['ast'] is not None
                except json.JSONDecodeError as e:
                    result['errors'].append(f'Failed to parse AST JSON: {str(e)}')
                    result['errors'].append(f'AST output: {ast_json_str[:200]}')
            else:
                result['errors'].append('Unexpected analyzer output format')
                result['errors'].append(f'Output: {output[:500]}')
            
            # Perform semantic analysis
            if result['syntax_analysis']['ast']:
                semantic_info = perform_semantic_analysis(result['lexical_analysis']['tokens'], result['syntax_analysis']['ast'])
                result['semantic_analysis'] = semantic_info
            
            result['success'] = True
            
        finally:
            os.chdir(original_cwd)
        
    except Exception as e:
        result['errors'].append(f'Unexpected error: {str(e)}')
        import traceback
        result['errors'].append(traceback.format_exc())
    
    return JsonResponse(result)


def perform_semantic_analysis(tokens, ast):
    """Perform semantic analysis on tokens and AST"""
    semantic_info = {
        'variables': [],
        'scopes': [],
        'errors': []
    }
    
    # C/C++ keywords
    c_keywords = {
        'INT', 'CHAR', 'FLOAT', 'DOUBLE', 'VOID',
        'IF', 'ELSE', 'WHILE', 'FOR', 'DO', 'SWITCH', 'CASE', 'BREAK', 'CONTINUE',
        'RETURN', 'INCLUDE', 'DEFINE', 'MAIN',
        'PRINTF', 'SCANF', 'MALLOC', 'FREE',
        'STRUCT', 'TYPEDEF', 'ENUM', 'UNION',
        'CONST', 'STATIC', 'EXTERN', 'VOLATILE',
        'SIZEOF', 'NULL'
    }
    
    # Extract variable declarations (int, char, float, double)
    variables_seen = set()
    for idx, token in enumerate(tokens):
        if token.get('type') == 'KEYWORD' and token.get('value') in ['INT', 'CHAR', 'FLOAT', 'DOUBLE']:
            # Look for identifier after type keyword
            var_type = token.get('value').lower()
            if idx + 1 < len(tokens):
                next_token = tokens[idx + 1]
                if next_token.get('type') == 'IDENTIFIER':
                    var_name = next_token.get('value')
                    if var_name not in variables_seen:
                        semantic_info['variables'].append({
                            'name': var_name,
                            'type': var_type,
                            'line': token.get('line', 0),
                            'declared': True
                        })
                        variables_seen.add(var_name)
    
    # Check for undefined variables
    for token in tokens:
        if token.get('type') == 'IDENTIFIER':
            var_name = token.get('value')
            # Skip C/C++ keywords
            if var_name.upper() not in c_keywords:
                if var_name not in variables_seen:
                    semantic_info['errors'].append({
                        'type': 'undefined_variable',
                        'variable': var_name,
                        'line': token.get('line', 0),
                        'message': f'Variable "{var_name}" used but not declared'
                    })
    
    return semantic_info
