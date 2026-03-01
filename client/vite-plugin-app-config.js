const fs = require('fs');
const path = require('path');
const yaml = require('js-yaml');

// 加载配置
const configPath = path.join(__dirname, '../config/app.yaml');
const fileContents = fs.readFileSync(configPath, 'utf8');
const appConfig = yaml.load(fileContents);

function vitePluginAppConfig() {
  return {
    name: 'vite-plugin-app-config',

    config() {
      return {
        define: {
          'import.meta.env.VITE_SKIP_AUTH': JSON.stringify(process.env.NODE_ENV === 'development'),
          'import.meta.env.VITE_APP_CONFIG': JSON.stringify(appConfig),
          'import.meta.env.VITE_APP_TITLE': JSON.stringify(appConfig.frontend.default_title)
        }
      };
    }
  };
}

module.exports = vitePluginAppConfig;
