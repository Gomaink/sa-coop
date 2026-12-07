import os
import sys

RAW = """
=== SYSTEM ===|=== SISTEMA ===|=== СИСТЕМА ===
@NL@=== DEPENDENCIES ===|@NL@=== DEPENDÊNCIAS ===|@NL@=== ЗАВИСИМОСТИ ===
@NL@=== GAME ===|@NL@=== JOGO ===|@NL@=== ИГРА ===
@NL@=== WINE PREFIX ===|@NL@=== PREFIXO DO WINE ===|@NL@=== ПРЕФИКС WINE ===
OS: {0}|Sistema: {0}|Система: {0}
Architecture: {0}|Arquitetura: {0}|Архитектура: {0}
Kernel: {0}|Kernel: {0}|Ядро: {0}
{0} not found|{0} não encontrado|{0} не найден
Missing file: {0}|Arquivo ausente: {0}|Файл не найден: {0}
Errors: {0}|Erros: {0}|Ошибки: {0}
Warnings: {0}|Avisos: {0}|Предупреждения: {0}
Environment requires attention.|O ambiente requer atenção.|Необходимо проверить окружение.
Basic environment checks passed.|Verificações básicas concluídas com sucesso.|Основные проверки пройдены.
This tool targets Linux|Esta ferramenta foi desenvolvida para Linux|Эта утилита предназначена для Linux
Unable to query Wine version|Não foi possível consultar a versão do Wine|Не удалось определить версию Wine
Game directory not found: {0}|Diretório do jogo não encontrado: {0}|Папка игры не найдена: {0}
Available storage: {0:.2f} GiB|Espaço disponível: {0:.2f} GiB|Свободное место: {0:.2f} GiB
Less than 2 GiB of available storage|Menos de 2 GiB de espaço disponível|Свободно менее 2 GiB
Managed Linux installation detected|Instalação Linux gerenciada detectada|Обнаружена управляемая установка Linux
Installation manifest not found|Manifesto da instalação não encontrado|Манифест установки не найден
Existing SA:COOP installation detected|Instalação existente do SA:COOP detectada|Обнаружена существующая установка SA:COOP
SA:COOP not installed|SA:COOP não instalado|SA:COOP не установлен
Initialized prefix: {0}|Prefixo inicializado: {0}|Префикс инициализирован: {0}
Prefix not initialized: {0}|Prefixo não inicializado: {0}|Префикс не инициализирован: {0}
No explicit Wine prefix provided|Nenhum prefixo do Wine informado|Префикс Wine не указан
SA:COOP Linux environment diagnostic|Diagnóstico do ambiente SA:COOP Linux|Диагностика окружения SA:COOP Linux
Package contains a reserved manifest|O pacote contém um manifesto reservado|Пакет содержит зарезервированный манифест
Manifest created: {0} files|Manifesto criado: {0} arquivos|Манифест создан: {0} файлов
Missing game file: {0}|Arquivo do jogo ausente: {0}|Файл игры не найден: {0}
Existing installation detected: {0}|Instalação existente detectada: {0}|Обнаружена существующая установка: {0}
Confirm a working ASI loader with --existing-loader|Confirme um carregador ASI funcional com --existing-loader|Подтвердите наличие загрузчика ASI с помощью --existing-loader
Game: {0}|Jogo: {0}|Игра: {0}
Archive: {0}|Arquivo: {0}|Архив: {0}
ASI loader: preserve existing vorbisFile.dll|Carregador ASI: preservar vorbisFile.dll existente|Загрузчик ASI: сохранить существующий vorbisFile.dll
Unsafe archive path: {0}|Caminho inseguro no arquivo: {0}|Небезопасный путь в архиве: {0}
Noncanonical archive path: {0}|Caminho não canônico no arquivo: {0}|Неканонический путь в архиве: {0}
Reserved manifest path: {0}|Caminho reservado do manifesto: {0}|Зарезервированный путь манифеста: {0}
Archive path conflict: {0}|Conflito de caminhos no arquivo: {0}|Конфликт путей в архиве: {0}
Symbolic link rejected: {0}|Link simbólico rejeitado: {0}|Символическая ссылка отклонена: {0}
Duplicate archive entry: {0}|Entrada duplicada no arquivo: {0}|Повторная запись в архиве: {0}
Incomplete SA:COOP package|Pacote SA:COOP incompleto|Неполный пакет SA:COOP
Archive entries: {0}|Entradas do arquivo: {0}|Записей в архиве: {0}
Install size: {0:.1f} MiB|Tamanho da instalação: {0:.1f} MiB|Размер установки: {0:.1f} MiB
Dry run successful. No files modified.|Simulação concluída. Nenhum arquivo modificado.|Проверка завершена. Файлы не изменены.
Insufficient disk space|Espaço em disco insuficiente|Недостаточно места на диске
Destination already exists: {0}|O destino já existe: {0}|Путь назначения уже существует: {0}
SA:COOP installed successfully.|SA:COOP instalado com sucesso.|SA:COOP успешно установлен.
Existing ASI loader preserved.|Carregador ASI existente preservado.|Существующий загрузчик ASI сохранён.
SA:COOP Linux installer|Instalador SA:COOP Linux|Установщик SA:COOP Linux
Error: {0}|Erro: {0}|Ошибка: {0}
Invalid installation item: {0}|Item de instalação inválido: {0}|Неверный элемент установки: {0}
Managed installation manifest not found|Manifesto da instalação gerenciada não encontrado|Манифест управляемой установки не найден
Unsupported manifest schema|Esquema de manifesto incompatível|Неподдерживаемая схема манифеста
Reversible SA:COOP uninstaller|Desinstalador reversível do SA:COOP|Удаление SA:COOP с возможностью восстановления
GTA executable not found|Executável do GTA não encontrado|Исполняемый файл GTA не найден
Unsafe backup directory|Diretório de backup inseguro|Небезопасная папка резервных копий
Invalid backup name|Nome de backup inválido|Неверное имя резервной копии
Backup not found|Backup não encontrado|Резервная копия не найдена
Restore destination already exists: {0}|Destino da restauração já existe: {0}|Путь восстановления уже существует: {0}
Restore from: {0}|Restaurar de: {0}|Восстановление из: {0}
SA:COOP restored successfully.|SA:COOP restaurado com sucesso.|SA:COOP успешно восстановлен.
Will move coop.asi and coop/ into a backup.|coop.asi e coop/ serão movidos para um backup.|coop.asi и coop/ будут перемещены в резервную копию.
Game files and ASI loader will be preserved.|Arquivos do jogo e carregador ASI serão preservados.|Файлы игры и загрузчик ASI будут сохранены.
Profiles, saves and settings will remain in backup.|Perfis, saves e configurações permanecerão no backup.|Профили, сохранения и настройки останутся в резервной копии.
SA:COOP uninstalled successfully.|SA:COOP desinstalado com sucesso.|SA:COOP успешно удалён.
Backup: {0}|Backup: {0}|Резервная копия: {0}
Backup ID: {0}|ID do backup: {0}|ID резервной копии: {0}
Unsafe manifest path: {0}|Caminho inseguro no manifesto: {0}|Небезопасный путь в манифесте: {0}
Duplicate manifest path: {0}|Caminho duplicado no manifesto: {0}|Повторный путь в манифесте: {0}
Unsupported file: {0}|Arquivo não suportado: {0}|Неподдерживаемый файл: {0}
User file conflicts with new package: {0}|Arquivo do usuário conflita com o novo pacote: {0}|Файл пользователя конфликтует с новым пакетом: {0}
Path conflict: {0}|Conflito de caminhos: {0}|Конфликт путей: {0}
Checking current installation...|Verificando a instalação atual...|Проверка текущей установки...
Package already installed. Use --allow-same-package for reinstall tests.|Pacote já instalado. Use --allow-same-package para testar a reinstalação.|Пакет уже установлен. Используйте --allow-same-package для проверки переустановки.
Current package: {0}|Pacote atual: {0}|Текущий пакет: {0}
New package: {0}|Novo pacote: {0}|Новый пакет: {0}
User files to preserve: {0}|Arquivos do usuário a preservar: {0}|Сохраняемые файлы пользователя: {0}
Dry run successful. Installation unchanged.|Simulação concluída. Instalação inalterada.|Проверка завершена. Установка не изменена.
Checking staged installation...|Verificando a instalação preparada...|Проверка подготовленной установки...
Activation failed. Restoring previous version...|Falha na ativação. Restaurando a versão anterior...|Не удалось применить обновление. Восстановление предыдущей версии...
SA:COOP updated successfully.|SA:COOP atualizado com sucesso.|SA:COOP успешно обновлён.
Preserved user files: {0}|Arquivos do usuário preservados: {0}|Сохранено файлов пользователя: {0}
SA:COOP Linux updater|Atualizador SA:COOP Linux|Обновление SA:COOP Linux
Unsupported manifest version|Versão de manifesto incompatível|Неподдерживаемая версия манифеста
UNSAFE: {0}|INSEGURO: {0}|НЕБЕЗОПАСНО: {0}
MISSING: {0}|AUSENTE: {0}|ОТСУТСТВУЕТ: {0}
MODIFIED: {0}|MODIFICADO: {0}|ИЗМЕНЁН: {0}
Files checked: {0}|Arquivos verificados: {0}|Проверено файлов: {0}
Integrity failures: {0}|Falhas de integridade: {0}|Ошибки целостности: {0}
Installation integrity verified.|Integridade da instalação verificada.|Целостность установки подтверждена.
Verify SA:COOP Linux installation|Verificar instalação SA:COOP Linux|Проверка установки SA:COOP Linux
Unsupported language|Idioma não suportado|Неподдерживаемый язык
Custom SACOOP_CONFIG is active|SACOOP_CONFIG personalizado está ativo|Используется пользовательский SACOOP_CONFIG
Unsafe configuration path|Caminho de configuração inseguro|Небезопасный путь конфигурации
Language sync: start the game once to generate coop.ini.|Sincronização: inicie o jogo uma vez para gerar coop.ini.|Синхронизация: запустите игру для создания coop.ini.
Invalid configuration file|Arquivo de configuração inválido|Неверный файл конфигурации
Configuration is a managed package file|A configuração é um arquivo gerenciado do pacote|Конфигурация является управляемым файлом пакета
Game language already synchronized: {0}|Idioma do jogo já sincronizado: {0}|Язык игры уже синхронизирован: {0}
Game language synchronized: {0}|Idioma do jogo sincronizado: {0}|Язык игры синхронизирован: {0}
Language sync error: {0}|Erro na sincronização de idioma: {0}|Ошибка синхронизации языка: {0}
Wine is not installed.|Wine não está instalado.|Wine не установлен.
Missing required file: {0}|Arquivo obrigatório ausente: {0}|Необходимый файл отсутствует: {0}
Usage: {0} <game-directory> <wine-prefix> [ru|en|pt-BR]|Uso: {0} <diretório-do-jogo> <prefixo-wine> [ru|en|pt-BR]|Использование: {0} <папка-игры> <префикс-wine> [ru|en|pt-BR]
"""

CATALOG = {}

for line in RAW.strip().splitlines():
    en, pt, ru = (
        part.replace("@LANGS@", "[ru|en|pt-BR]")
        for part in line.replace(
            "[ru|en|pt-BR]", "@LANGS@"
        ).split("|")
    )
    CATALOG[en.replace("@NL@", "\n")] = (
        pt.replace("@NL@", "\n"),
        ru.replace("@NL@", "\n")
    )


def tr(message, *args):
    lang = os.environ.get("SACOOP_UI_LANGUAGE", "en").lower()

    if lang.startswith("pt"):
        message = CATALOG.get(message, (message, message))[0]
    elif lang.startswith("ru"):
        message = CATALOG.get(message, (message, message))[1]

    return message.format(*args)


if __name__ == "__main__":
    print(tr(sys.argv[1], *sys.argv[2:]))
